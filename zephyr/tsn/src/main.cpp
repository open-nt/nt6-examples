// MIT License - see LICENSE
/*!
    \page zephyr-tsn.html
    \title Zephyr: Time-Sensitive Networking Self-Test
    \brief Nt Tsn on Zephyr, under QEMU or on an i.MX RT1170 EVK.

    Checks Nt Tsn on Zephyr: the clock of the network's time (the Ethernet controller's PTP clock
    where the board has one, which gPTP keeps in step, or else the kernel's real-time clock), the
    arithmetic of a gate schedule, a configuration read from JSON and handed to the Ethernet driver,
    the offloads the driver reports, a real-time cycle timer, UDP datagrams with a priority and a
    launch time over the loopback interface, a lock-free ring buffer between two threads, and the
    monitor's signals. It prints PASS or FAIL.

    \section1 Building and running

    A Zephyr application, built with west against a checkout of Nt; see \l{Zephyr examples}:

    \badcode
    west build -b mps2/an385 zephyr/tsn -t run -- -DNT_ROOT=$PWD/../Nt6
    west build -b mimxrt1170_evk/mimxrt1176/cm7 zephyr/tsn -- -DNT_ROOT=$PWD/../Nt6
    \endcode

    \section1 Classes used

    QCoreApplication, QHostAddress, QString, QThread, QTimer, QTsnClock, QTsnConfiguration,
    QTsnCycleTimer, QTsnInterface, QTsnMonitor, QTsnRingBuffer, QTsnSchedule, QTsnStatistics,
    QTsnStream, QTsnUdpSocket.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/zephyr/tsn/src/main.cpp}{zephyr/tsn/src/main.cpp}
*/
#include <QtCore/QCoreApplication>
#include <QtCore/QElapsedTimer>
#include <QtCore/QThread>
#include <QtCore/QTimer>
#include <QtNetwork/QHostAddress>
#include <QtTsn/QtTsn>

#include <zephyr/net/net_ip.h>

#include <cstdio>

namespace {

int g_failures = 0;

void check(bool ok, const char *what, const QString &detail = QString()) {
    std::printf("  %-38s %s%s%s\n", what, ok ? "ok" : "FAILED", detail.isEmpty() ? "" : "  ",
                detail.toUtf8().constData());
    if (!ok)
        ++g_failures;
}

template <typename F> bool waitFor(F done, int msec) {
    QElapsedTimer t;
    t.start();
    while (!done()) {
        if (t.elapsed() > msec)
            return false;
        QCoreApplication::processEvents(QEventLoop::AllEvents, 5);
        QThread::msleep(1);
    }
    return true;
}

// The priority map that Zephyr was built with (CONFIG_NET_TC_TX_COUNT): an interface takes only this one.
QList<int> zephyrPriorityMap() {
    QList<int> map(16, 0);
    for (int p = 0; p < 8; ++p)
        map[p] = net_tx_priority2tc(static_cast<enum net_priority>(p));
    return map;
}

QTsnConfiguration plainConfiguration(const QString &interfaceName) {
    QTsnConfiguration c;
    c.setInterfaceName(interfaceName);
    c.setTrafficClassCount(CONFIG_NET_TC_TX_COUNT);
    c.setPriorityMap(zephyrPriorityMap());
    QList<QTsnConfiguration::QueueRange> queues;
    for (int tc = 0; tc < CONFIG_NET_TC_TX_COUNT; ++tc)
        queues.append({1, tc});
    c.setQueues(queues);
    return c;
}

void checkClock() {
    const QTsnClock clock;
    const qint64 a = clock.now();
    const qint64 b = clock.now();
    check(clock.isValid() && a > 0 && b >= a, "QTsnClock reads",
          clock.nativeClockId() == 1 ? QStringLiteral("PTP clock %1").arg(clock.deviceName())
                                     : QStringLiteral("kernel real-time clock"));
    qint64 uncertainty = -1;
    check(clock.offsetFromSystemClock(&uncertainty) == 0 && uncertainty == 0, "system clock against itself");
    check(!QTsnClock::fromDevice(QStringLiteral("no-such-clock")).isValid(), "missing clock device refused");
}

void checkScheduleAndJson() {
    QTsnSchedule s;
    s.appendEntry(0x1, 100000);
    s.appendEntry(0x2, 900000);
    qint64 end = 0;
    check(s.isValid() && s.nextGateOpen(0, 1150000, &end) == 2000000 && end == 2100000, "gate schedule arithmetic");

    const QByteArray json = R"({"interface": "eth0", "trafficClasses": 2,
        "priorityMap": [1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1],
        "queues": [{"count": 1, "offset": 0}, {"count": 1, "offset": 1}],
        "offload": "full",
        "schedule": {"baseTime": "1765750000000000000",
                     "entries": [{"gates": "0x1", "interval": 100000}, {"gates": "0x2", "interval": 900000}]},
        "streams": [{"name": "control", "destination": "239.0.0.1", "port": 7000, "priority": 1,
                     "period": 1000000, "maxFrameSize": 128}]})";
    QString error;
    const QTsnConfiguration c = QTsnConfiguration::fromJson(json, &error);
    check(error.isEmpty() && c.isValid() && c.schedule().baseTime() == Q_INT64_C(1765750000000000000),
          "QTsnConfiguration from JSON", error);
    check(QTsnConfiguration::fromJson(c.toJson()) == c, "JSON round trip");
}

void checkInterface() {
    QString ethernet;
    for (const QString &name : QTsnInterface::interfaceNames()) {
        if (QTsnInterface(name).linkSpeed() > 0) {
            ethernet = name;
            break;
        }
    }
    check(!ethernet.isEmpty(), "an Ethernet interface", ethernet);
    if (ethernet.isEmpty())
        return;
    QTsnInterface nic(ethernet);
    const QTsnInterface::Capabilities caps = nic.capabilities();
    QStringList offloads;
    if (caps & QTsnInterface::HardwareScheduling)
        offloads << QStringLiteral("Qbv");
    if (caps & QTsnInterface::HardwareCreditShaping)
        offloads << QStringLiteral("Qav");
    if (caps & QTsnInterface::HardwareLaunchTime)
        offloads << QStringLiteral("launch time");
    if (caps & QTsnInterface::HardwareClock)
        offloads << QStringLiteral("PTP clock");
    check(nic.exists() && nic.index() > 0 && nic.transmitQueueCount() >= 1, "interface reports itself",
          offloads.isEmpty() ? QStringLiteral("no offloads") : offloads.join(QLatin1String(", ")));

    QTsnConfiguration plain = plainConfiguration(ethernet);
    check(nic.apply(plain), "priority map installs", nic.errorString());

    QTsnConfiguration wrongMap = plain;
    QList<int> map = wrongMap.priorityMap();
    map[0] = map[0] == 0 ? 1 : 0;
    wrongMap.setPriorityMap(map);
    check(!nic.apply(wrongMap) && nic.errorString().contains(QStringLiteral("maps priority")),
          "a map Zephyr was not built with refused");

    QTsnConfiguration scheduled = plain;
    QTsnSchedule s;
    s.appendEntry(0x1, 100000);
    s.appendEntry(0x2, 900000);
    scheduled.setSchedule(s);
    scheduled.setOffload(QTsnConfiguration::FullOffload);
    const bool applied = nic.apply(scheduled);
    if (caps & QTsnInterface::HardwareScheduling)
        check(applied, "schedule offloaded to the driver", nic.errorString());
    else
        check(!applied && nic.errorString().contains(QStringLiteral("802.1Qbv")),
              "schedule refused without Qbv offload", nic.errorString());
    check(nic.reset(), "reset", nic.errorString());
}

void checkCycleTimer() {
    QTsnStatistics statistics;
    QTsnCycleTimer timer;
    timer.setCycleTime(10000000); // 10 ms
    timer.setStatistics(&statistics);
    qint64 previous = -1;
    quint64 missedBefore = 0;
    bool regular = true;
    for (int i = 0; i < 20; ++i) {
        const qint64 cycle = timer.waitForNextCycle();
        const qint64 now = QTsnClock().now();
        const auto skipped = static_cast<qint64>(timer.missedCycles() - missedBefore);
        missedBefore = timer.missedCycles();
        if (cycle < 0 || cycle % 10000000 != 0 || now < cycle ||
            (previous >= 0 && cycle != previous + 10000000 * (1 + skipped)))
            regular = false;
        previous = cycle;
    }
    check(regular && statistics.snapshot().cycles == 20, "QTsnCycleTimer, 20 cycles of 10 ms",
          QStringLiteral("late by %1 us at most, %2 missed")
              .arg(timer.maxWakeLatency() / 1000)
              .arg(timer.missedCycles()));
}

void checkUdp() {
    QTsnUdpSocket receiver;
    QTsnUdpSocket sender;
    const bool bound = receiver.bind(QHostAddress(QHostAddress::LocalHost), 0) &&
                       sender.bind(QHostAddress(QHostAddress::LocalHost), 0);
    check(bound, "QTsnUdpSocket binds", receiver.errorString() + sender.errorString());
    if (!bound)
        return;
    check(sender.setPriority(1), "SO_PRIORITY", sender.errorString());
    check(sender.setLaunchTime(QTsnClock()), "SO_TXTIME", sender.errorString());
    check(receiver.setTimestamping(QTsnUdpSocket::HardwareReceiveTimestamps), "SO_TIMESTAMPING",
          receiver.errorString());
    const QByteArray payload("cycle 42");
    const qint64 n = sender.writeDatagram(payload.constData(), payload.size(), QHostAddress(QHostAddress::LocalHost),
                                          receiver.localPort(), QTsnClock().now() + 1000000);
    char buffer[32] = {};
    const bool arrived = n == payload.size() && receiver.waitForReadyRead(2000) &&
                         receiver.readDatagram(buffer, sizeof buffer) == payload.size() &&
                         QByteArray(buffer, payload.size()) == payload;
    check(arrived, "datagram with a launch time", sender.errorString());
    check(sender.takeLaunchTimeErrors() == 0, "no launch-time errors");

    for (const QString &name : QTsnInterface::interfaceNames()) {
        if (QTsnInterface(name).linkSpeed() <= 0)
            continue;
        QTsnUdpSocket onInterface;
        check(onInterface.bind(QHostAddress(QHostAddress::AnyIPv4), 0) && onInterface.bindToInterface(name),
              "SO_BINDTODEVICE", onInterface.errorString());
        break;
    }
}

void checkRingBuffer() {
    QTsnRingBuffer<int> ring(32);
    constexpr int count = 5000;
    QThread *producer = QThread::create([&ring] {
        for (int i = 0; i < count;) {
            if (ring.push(i))
                ++i;
            else
                QThread::yieldCurrentThread();
        }
    });
    producer->start();
    int expected = 0;
    bool ordered = true;
    QElapsedTimer t;
    t.start();
    while (expected < count && t.elapsed() < 10000) {
        int v = -1;
        if (ring.pop(&v)) {
            ordered = ordered && v == expected;
            ++expected;
        } else {
            QThread::yieldCurrentThread();
        }
    }
    producer->wait();
    delete producer;
    check(ordered && expected == count, "QTsnRingBuffer between threads");
}

void checkMonitor() {
    QTsnStatistics statistics;
    QTsnMonitor monitor;
    monitor.setStatistics(&statistics);
    monitor.setInterval(20);
    quint64 missed = 0;
    QObject::connect(&monitor, &QTsnMonitor::deadlinesMissed, [&missed](quint64 cycles, quint64) { missed += cycles; });
    monitor.start();
    statistics.recordCycle(100, 3);
    check(waitFor([&missed] { return missed > 0; }, 2000) && missed == 3, "QTsnMonitor::deadlinesMissed");
    monitor.stop();
}

} // namespace

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    std::printf("Nt %s TSN on Zephyr\n", qVersion());
    QTimer::singleShot(0, &app, [&app] {
        checkClock();
        checkScheduleAndJson();
        checkInterface();
        checkCycleTimer();
        checkUdp();
        checkRingBuffer();
        checkMonitor();
        std::printf("Nt TSN sample: %s\n", g_failures ? "FAIL" : "PASS");
        app.quit();
    });
    return app.exec();
}
