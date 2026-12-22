// MIT License - see LICENSE
/*!
    \page canmodbusgateway.html
    \title CAN to Modbus Gateway
    \brief Signals of a CAN bus, decoded with a DBC file, served to Modbus TCP clients.

    A gateway between the CAN bus of a vehicle and a Modbus TCP network, as a mission computer might run to let a
    control panel or a SCADA system see the vehicle. It decodes the frames of the bus with the messages of a DBC file
    and keeps the latest value of each signal in an input register, as the value times ten. A client that writes
    holding register 0 sets a target speed, which the gateway sends on the bus in a command frame.

    \badcode
    can_modbus_gateway --selftest                                  # all in one process; checks itself
    can_modbus_gateway --interface vcan0 --port 1502               # SocketCAN and the built-in DBC
    can_modbus_gateway --dbc vehicle.dbc --interface can0          # signals of your own DBC file
    \endcode

    With \c --selftest an engine controller on a virtual CAN bus inside the process sends its frames, and a Modbus
    client reads the registers back and writes a target speed, which the controller receives. Without it, try it on
    a virtual SocketCAN interface and send a frame with \c cansend from can-utils:

    \badcode
    sudo modprobe vcan && sudo ip link add vcan0 type vcan && sudo ip link set up vcan0
    build/can_modbus_gateway --interface vcan0 --port 1502 &
    cansend vcan0 123#D0070000820000
    \endcode

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}); this one needs an Nt
    with the CAN frame processor and Modbus of Nt SerialBus:

    \badcode
    cmake --build build --target can_modbus_gateway
    build/can_modbus_gateway --selftest
    \endcode

    \section1 Classes used

    QCanBus, QCanBusDevice, QCanBusFrame, QCanDbcFileParser, QCanFrameProcessor, QCanMessageDescription,
    QCanSignalDescription, QCommandLineParser, QCoreApplication, QModbusDataUnit, QModbusReply, QModbusServer,
    QModbusTcpClient, QModbusTcpServer, QTimer.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/serialbus/gateway.cpp}{serialbus/gateway.cpp}
*/

#include <QtCore>
#include <QtNetwork>
#include <QtSerialBus>

#include <cmath>
#include <cstdio>
#include <memory>

namespace {

// The DBC of the built-in vehicle: an engine controller, a battery, and the command frame that the gateway sends.
const char *const kVehicleDbc = R"(VERSION ""

BU_: ECU BMS Gateway

BO_ 291 Engine: 8 ECU
 SG_ Rpm : 0|16@1+ (0.5,0) [0|8000] "rpm" Gateway
 SG_ Coolant : 16|8@1+ (1,-40) [-40|215] "degC" Gateway
 SG_ Speed : 24|16@1+ (0.01,0) [0|250] "km/h" Gateway

BO_ 512 Battery: 4 BMS
 SG_ Volts : 0|16@1+ (0.01,0) [0|40] "V" Gateway
 SG_ Amps : 16|16@1- (0.1,0) [-500|500] "A" Gateway

BO_ 768 Command: 2 Gateway
 SG_ TargetSpeed : 0|16@1+ (0.1,0) [0|200] "km/h" ECU
)";

constexpr quint32 CommandId = 768;

struct Register {
    QtCanBus::UniqueId message;
    QString signal;
};

class Gateway {
public:
    // Reads the DBC (the built-in one if dbcFile is empty) and lays out one input register for each signal.
    bool load(const QString &dbcFile) {
        QCanDbcFileParser parser;
        const bool ok = dbcFile.isEmpty() ? parser.parseData(QString::fromUtf8(kVehicleDbc)) : parser.parse(dbcFile);
        if (!ok) {
            std::fprintf(stderr, "gateway: %s\n", qPrintable(parser.errorString()));
            return false;
        }
        for (const QString &warning : parser.warnings())
            std::fprintf(stderr, "gateway: %s\n", qPrintable(warning));
        m_processor.setUniqueIdDescription(QCanDbcFileParser::uniqueIdDescription());
        m_processor.setMessageDescriptions(parser.messageDescriptions());
        for (const QCanMessageDescription &message : parser.messageDescriptions()) {
            if (static_cast<quint32>(message.uniqueId()) == CommandId)
                continue;
            for (const QCanSignalDescription &s : message.signalDescriptions()) {
                std::printf("input register %3lld: %s.%s (%s, times 10)\n", static_cast<long long>(m_registers.size()),
                            qPrintable(message.name()), qPrintable(s.name()), qPrintable(s.physicalUnit()));
                m_registers.append({message.uniqueId(), s.name()});
            }
        }
        return true;
    }

    // Opens the CAN device and starts the Modbus TCP server on port.
    bool start(const QString &plugin, const QString &interfaceName, quint16 port) {
        QString error;
        m_can.reset(QCanBus::instance()->createDevice(plugin, interfaceName, &error));
        if (!m_can || !m_can->connectDevice()) {
            std::fprintf(stderr, "gateway: cannot open %s %s: %s\n", qPrintable(plugin), qPrintable(interfaceName),
                         qPrintable(m_can ? m_can->errorString() : error));
            return false;
        }
        QObject::connect(m_can.get(), &QCanBusDevice::framesReceived, [this] { readFrames(); });

        QModbusDataUnitMap map;
        map.insert(QModbusDataUnit::InputRegisters,
                   {QModbusDataUnit::InputRegisters, 0, static_cast<quint16>(m_registers.size())});
        map.insert(QModbusDataUnit::HoldingRegisters, {QModbusDataUnit::HoldingRegisters, 0, 1});
        m_modbus.setMap(map);
        m_modbus.setConnectionParameter(QModbusDevice::NetworkAddressParameter, QStringLiteral("0.0.0.0"));
        m_modbus.setConnectionParameter(QModbusDevice::NetworkPortParameter, port);
        QObject::connect(&m_modbus, &QModbusServer::dataWritten,
                         [this](QModbusDataUnit::RegisterType table, int address, int) {
                             if (table == QModbusDataUnit::HoldingRegisters && address == 0)
                                 sendCommand();
                         });
        if (!m_modbus.connectDevice()) {
            std::fprintf(stderr, "gateway: cannot listen on port %u: %s\n", unsigned(port),
                         qPrintable(m_modbus.errorString()));
            return false;
        }
        std::printf("gateway: %s %s to Modbus TCP port %u\n", qPrintable(plugin), qPrintable(interfaceName),
                    unsigned(port));
        return true;
    }

private:
    void readFrames() {
        for (const QCanBusFrame &frame : m_can->readAllFrames()) {
            const QCanFrameProcessor::ParseResult result = m_processor.parseFrame(frame);
            if (m_processor.error() != QCanFrameProcessor::Error::None)
                continue; // a frame that the DBC does not describe
            for (qsizetype i = 0; i < m_registers.size(); ++i) {
                const Register &r = m_registers[i];
                if (r.message != result.uniqueId || !result.signalValues.contains(r.signal))
                    continue;
                // Registers are 16 bits: the value times ten, as a two's complement number.
                const double scaled = std::round(result.signalValues.value(r.signal).toDouble() * 10.0);
                const auto raw = static_cast<qint16>(qBound(-32768.0, scaled, 32767.0));
                m_modbus.setData(QModbusDataUnit::InputRegisters, static_cast<quint16>(i), static_cast<quint16>(raw));
            }
        }
    }

    void sendCommand() {
        quint16 target = 0;
        m_modbus.data(QModbusDataUnit::HoldingRegisters, 0, &target);
        const QCanBusFrame frame = m_processor.prepareFrame(QtCanBus::UniqueId{CommandId},
                                                            {{QStringLiteral("TargetSpeed"), target / 10.0}});
        if (m_processor.error() == QCanFrameProcessor::Error::None)
            m_can->writeFrame(frame);
        else
            std::fprintf(stderr, "gateway: %s\n", qPrintable(m_processor.errorString()));
    }

    QCanFrameProcessor m_processor;
    QList<Register> m_registers;
    std::unique_ptr<QCanBusDevice> m_can;
    QModbusTcpServer m_modbus;
};

// The self-test: an engine controller and a battery on the virtual bus, the gateway, and a Modbus client.
int selfTest() {
    Gateway gateway;
    quint16 port = 15020;
    for (QTcpServer probe; !probe.listen(QHostAddress::LocalHost, port) && port < 15100;)
        ++port; // a free port, in case another test has this one
    if (!gateway.load(QString()) || !gateway.start(QStringLiteral("virtualcan"), QStringLiteral("vehicle"), port))
        return 1;

    QString error;
    std::unique_ptr<QCanBusDevice> ecu(QCanBus::instance()->createDevice(QStringLiteral("virtualcan"),
                                                                       QStringLiteral("vehicle"), &error));
    if (!ecu || !ecu->connectDevice())
        return 1;
    QCanFrameProcessor ecuSide;
    QCanDbcFileParser parser;
    parser.parseData(QString::fromUtf8(kVehicleDbc));
    ecuSide.setUniqueIdDescription(QCanDbcFileParser::uniqueIdDescription());
    ecuSide.setMessageDescriptions(parser.messageDescriptions());
    QTimer sender;
    QObject::connect(&sender, &QTimer::timeout, [&] {
        ecu->writeFrame(ecuSide.prepareFrame(QtCanBus::UniqueId{291}, {{QStringLiteral("Rpm"), 2100.5},
                                                                       {QStringLiteral("Coolant"), 88},
                                                                       {QStringLiteral("Speed"), 42.3}}));
        ecu->writeFrame(ecuSide.prepareFrame(QtCanBus::UniqueId{512}, {{QStringLiteral("Volts"), 27.6},
                                                                       {QStringLiteral("Amps"), -12.5}}));
    });
    sender.start(20);
    double commanded = -1;
    QObject::connect(ecu.get(), &QCanBusDevice::framesReceived, [&] {
        for (const QCanBusFrame &frame : ecu->readAllFrames()) {
            const auto result = ecuSide.parseFrame(frame);
            if (result.uniqueId == QtCanBus::UniqueId{CommandId})
                commanded = result.signalValues.value(QStringLiteral("TargetSpeed")).toDouble();
        }
    });

    QModbusTcpClient client;
    client.setConnectionParameter(QModbusDevice::NetworkPortParameter, port);
    client.connectDevice();
    int failures = 0;
    QEventLoop loop;
    QTimer::singleShot(10000, &loop, [&] {
        std::fprintf(stderr, "selftest: timed out\n");
        ++failures;
        loop.quit();
    });
    QObject::connect(&client, &QModbusDevice::stateChanged, [&](QModbusDevice::State state) {
        if (state != QModbusDevice::ConnectedState)
            return;
        QTimer::singleShot(200, [&] { // let a few frames arrive
            QModbusReply *read = client.sendReadRequest(QModbusDataUnit(QModbusDataUnit::InputRegisters, 0, 5), 1);
            QObject::connect(read, &QModbusReply::finished, [&, read] {
                const QList<quint16> values = read->result().values();
                std::printf("selftest: registers");
                for (quint16 v : values)
                    std::printf(" %d", static_cast<qint16>(v));
                std::printf("\n");
                const QList<quint16> expected{21005, 880, 423, 276, static_cast<quint16>(-125)};
                if (read->error() != QModbusDevice::NoError || values != expected) {
                    std::fprintf(stderr, "selftest: unexpected registers (%s)\n", qPrintable(read->errorString()));
                    ++failures;
                }
                read->deleteLater();
                QModbusReply *write = client.sendWriteRequest(
                    QModbusDataUnit(QModbusDataUnit::HoldingRegisters, 0, QList<quint16>{425}), 1);
                QObject::connect(write, &QModbusReply::finished, [&, write] {
                    write->deleteLater();
                    QTimer::singleShot(200, &loop, &QEventLoop::quit);
                });
            });
        });
    });
    loop.exec();
    if (std::abs(commanded - 42.5) > 1e-9) {
        std::fprintf(stderr, "selftest: the bus got a target speed of %g, not 42.5\n", commanded);
        ++failures;
    }
    std::printf("selftest: %s\n", failures == 0 ? "PASS" : "FAIL");
    return failures == 0 ? 0 : 1;
}

} // namespace

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    QCommandLineParser parser;
    parser.setApplicationDescription("Serves the signals of a CAN bus to Modbus TCP clients.");
    parser.addHelpOption();
    parser.addOption(QCommandLineOption("dbc", "DBC file of the bus (default: the built-in vehicle).", "file"));
    parser.addOption(QCommandLineOption("plugin", "CAN backend (default socketcan).", "name", "socketcan"));
    parser.addOption(QCommandLineOption("interface", "CAN interface (default can0).", "name", "can0"));
    parser.addOption(QCommandLineOption("port", "Modbus TCP port (default 1502).", "port", "1502"));
    parser.addOption(QCommandLineOption("selftest", "Run against a simulated vehicle and check the result."));
    parser.process(app);
    if (parser.isSet("selftest"))
        return selfTest();

    Gateway gateway;
    if (!gateway.load(parser.value("dbc")) ||
        !gateway.start(parser.value("plugin"), parser.value("interface"),
                       static_cast<quint16>(parser.value("port").toUInt())))
        return 1;
    return app.exec();
}
