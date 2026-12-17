// MIT License - see LICENSE
//
// Nt Tsn on a Zephyr board. It finds the Ethernet interface and its PTP clock, checks that the clock runs at the
// rate of the kernel's, runs a QTsnCycleTimer on it, and sends one UDP datagram a cycle to a PC, with a priority,
// asking for transmit timestamps. receiver.py, on the PC, measures the spacing of the datagrams as they arrive.
#include <QtCore/QCoreApplication>
#include <QtCore/QThread>
#include <QtNetwork/QHostAddress>
#include <QtNetwork/QNetworkInterface>
#include <QtTsn/QTsnClock>
#include <QtTsn/QTsnCycleTimer>
#include <QtTsn/QTsnInterface>
#include <QtTsn/QTsnTimeSync>
#include <QtTsn/QTsnUdpSocket>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <vector>

#ifndef TSN_PEER
#define TSN_PEER "192.168.1.41"
#endif

namespace {

constexpr quint16 Port = 5005;
constexpr qint64 CycleTime = 1000000; // 1 ms
constexpr int Cycles = 5000;

struct Datagram {
    quint32 sequence;
    quint32 wakeLatency; // ns
    qint64 cycleStart;   // PTP time, ns
};

bool waitForAddress(int seconds) {
    for (int i = 0; i < seconds * 10; ++i) {
        for (const QHostAddress &a : QNetworkInterface::allAddresses()) {
            if (a.protocol() == QAbstractSocket::IPv4Protocol && !a.isLoopback()) {
                std::printf("address                %s\n", a.toString().toUtf8().constData());
                return true;
            }
        }
        QThread::msleep(100);
    }
    return false;
}

const char *portStateName(QTsnTimeSync::PortState s) {
    static const char *names[] = {"unknown", "initializing", "faulty", "disabled", "listening",
                                  "pre-master", "master", "passive", "uncalibrated", "slave"};
    return names[s];
}

} // namespace

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    std::printf("\nNt Tsn on hardware\n");

    // The interface and what its driver offers.
    const QStringList names = QTsnInterface::interfaceNames();
    std::printf("interfaces             %s\n", names.join(QLatin1String(", ")).toUtf8().constData());
    if (names.isEmpty()) {
        std::printf("Nt Tsn hardware: FAIL (no interface)\n");
        return 1;
    }
    QTsnInterface iface(names.first());
    const QTsnInterface::Capabilities caps = iface.capabilities();
    std::printf("interface              %s (index %d, %d tx queues)\n", iface.name().toUtf8().constData(),
                iface.index(), iface.transmitQueueCount());
    std::printf("capabilities           0x%x:%s%s%s%s%s%s%s%s\n", unsigned(caps.toInt()),
                caps & QTsnInterface::SoftwareTimestamps ? " sw-timestamps" : "",
                caps & QTsnInterface::HardwareTransmitTimestamps ? " hw-tx-timestamps" : "",
                caps & QTsnInterface::HardwareReceiveTimestamps ? " hw-rx-timestamps" : "",
                caps & QTsnInterface::HardwareClock ? " ptp-clock" : "",
                caps & QTsnInterface::MultipleQueues ? " queues" : "",
                caps & QTsnInterface::HardwareScheduling ? " qbv" : "",
                caps & QTsnInterface::HardwareCreditShaping ? " qav" : "",
                caps & QTsnInterface::HardwareLaunchTime ? " launch-time" : "");

    // The PTP clock: valid, a hardware clock, and running at the rate of the kernel's clock.
    QTsnClock ptp = iface.clock();
    if (!ptp.isValid())
        ptp = QTsnClock::fromInterface(iface.name());
    std::printf("clock                  %s, %s%s\n", ptp.deviceName().toUtf8().constData(),
                ptp.isHardwareClock() ? "hardware" : "not hardware",
                ptp.isValid() ? "" : (" (" + ptp.errorString() + ")").toUtf8().constData());
    const QTsnClock sys = QTsnClock::systemClock();
    const qint64 p0 = ptp.now(), s0 = sys.now();
    QThread::msleep(2000);
    const qint64 p1 = ptp.now(), s1 = sys.now();
    const double ppm = (double(p1 - p0) / double(s1 - s0) - 1.0) * 1e6;
    std::printf("PTP clock over 2 s     %lld ns (kernel %lld ns, %+.1f ppm)\n", (long long)(p1 - p0),
                (long long)(s1 - s0), ppm);
    const bool clockOk = ptp.isHardwareClock() && p1 > p0 && ppm > -200 && ppm < 200;

    if (!waitForAddress(30))
        std::printf("address                none after 30 s (no link or no DHCP)\n");

    // gPTP: with a peer on a direct cable the port goes to slave or master; through a router it hears nobody.
    QTsnTimeSync sync;
    const QTsnTimeSync::Status st = sync.status();
    if (st.valid)
        std::printf("gPTP                   port %s, grandmaster %s, offset %lld ns, path delay %lld ns\n",
                    portStateName(st.portState),
                    QTsnTimeSync::clockIdentityText(st.grandmasterIdentity).toUtf8().constData(),
                    (long long)st.offsetFromMaster, (long long)st.peerMeanPathDelay);
    else
        std::printf("gPTP                   %s\n", sync.errorString().toUtf8().constData());

    // The socket: a priority, the interface, transmit timestamps.
    QTsnUdpSocket socket;
    const bool bound = socket.bind();
    std::printf("bind                   %s\n", bound ? "ok" : socket.errorString().toUtf8().constData());
    std::printf("priority 1             %s\n", socket.setPriority(1) ? "ok" : socket.errorString().toUtf8().constData());
    std::printf("bind to interface      %s\n",
                socket.bindToInterface(iface.name()) ? "ok" : socket.errorString().toUtf8().constData());
    const bool txStamps = socket.setTimestamping(QTsnUdpSocket::HardwareTransmitTimestamps);
    std::printf("hw tx timestamps       %s\n", txStamps ? "ok" : socket.errorString().toUtf8().constData());
    {
        // Launch time on a socket of its own: the datagrams below go out as soon as they are written.
        QTsnUdpSocket timed;
        timed.bind();
        const bool launch = timed.setLaunchTime(ptp);
        std::printf("launch time            %s\n", launch ? "ok" : timed.errorString().toUtf8().constData());
    }

    // The cycle: one datagram a millisecond, sent as soon as the cycle starts.
    const QHostAddress peer(QStringLiteral(TSN_PEER));
    std::printf("sending                %d datagrams, one every %lld us, to %s:%u\n", Cycles,
                (long long)(CycleTime / 1000), TSN_PEER, Port);
    // A link-local address is only used once the stack has checked that no one else has it: until then datagrams
    // are dropped. Send a first one until it goes.
    {
        const Datagram hello{0xffffffffu, 0, 0};
        int tries = 0;
        while (socket.writeDatagram(reinterpret_cast<const char *>(&hello), sizeof hello, peer, Port) != qint64(sizeof hello)
               && ++tries < 150)
            QThread::msleep(100);
        QThread::msleep(100);
    }
    QTsnCycleTimer timer(ptp);
    timer.setCycleTime(CycleTime);
    std::vector<qint64> latency;
    latency.reserve(Cycles);
    int sent = 0, sendErrors = 0, stamps = 0;
    QTsnUdpSocket::TransmitTimestamp ts[16];
    for (int i = 0; i < Cycles; ++i) {
        const qint64 start = timer.waitForNextCycle();
        const qint64 wake = timer.lastWakeLatency();
        latency.push_back(wake);
        Datagram d{quint32(i), quint32(std::max<qint64>(0, wake)), start};
        if (socket.writeDatagram(reinterpret_cast<const char *>(&d), sizeof d, peer, Port) == qint64(sizeof d))
            ++sent;
        else
            ++sendErrors;
        if (txStamps)
            stamps += int(socket.takeTransmitTimestamps(ts, 16));
    }
    // Late cycles (over 50 us): how many, and how far apart, to tell a periodic cause from a random one.
    std::vector<int> late;
    for (int i = 0; i < int(latency.size()); ++i) {
        if (latency[size_t(i)] > 50000)
            late.push_back(i);
    }
    std::printf("late cycles (>50 us)   %d", int(late.size()));
    if (late.size() > 2) {
        std::vector<int> gaps;
        for (size_t i = 1; i < late.size(); ++i)
            gaps.push_back(late[i] - late[i - 1]);
        std::sort(gaps.begin(), gaps.end());
        std::printf(", apart: min %d, median %d, max %d cycles", gaps.front(), gaps[gaps.size() / 2], gaps.back());
    }
    std::printf("\n");
    std::sort(latency.begin(), latency.end());
    const auto pct = [&](double p) { return (long long)latency[size_t(p * double(latency.size() - 1))]; };
    std::printf("cycles                 %llu, missed %llu\n", (unsigned long long)timer.cycleCount(),
                (unsigned long long)timer.missedCycles());
    std::printf("wake latency           median %lld ns, 99%% %lld ns, 99.9%% %lld ns, max %lld ns\n", pct(0.5),
                pct(0.99), pct(0.999), (long long)timer.maxWakeLatency());
    std::printf("datagrams              %d sent, %d failed, %d transmit timestamps\n", sent, sendErrors, stamps);

    // gPTP again, now that it has had the run to settle.
    const QTsnTimeSync::Status end = sync.status();
    if (end.valid)
        std::printf("gPTP at the end        port %s, grandmaster %s (priority1 %d), parent %s, steps %d, "
                    "peer delay %lld ns, rate ratio %.9f\n",
                    portStateName(end.portState),
                    QTsnTimeSync::clockIdentityText(end.grandmasterIdentity).toUtf8().constData(),
                    end.grandmasterPriority1,
                    QTsnTimeSync::clockIdentityText(end.parentIdentity).toUtf8().constData(), end.stepsRemoved,
                    (long long)end.peerMeanPathDelay, end.rateRatio);

    const bool ok = clockOk && timer.missedCycles() == 0 && sent == Cycles;
    std::printf("Nt Tsn hardware: %s\n", ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
}
