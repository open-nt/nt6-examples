// MIT License - see LICENSE
/*!
    \page btscan.html
    \title Bluetooth Scanner
    \brief Lists the Bluetooth devices nearby, and reads the battery level of a Low Energy device.

    A small Bluetooth tool on Nt Bluetooth. Without arguments it prints the adapters of the machine and the devices
    that a discovery finds, classic and Low Energy, with their signal strength and the services they announce. With
    --battery it connects to a Low Energy device and reads its Battery Level characteristic; with --services it lists
    the services of a classic device from its SDP server:

    \badcode
    btscan
    btscan --time 20 --le
    btscan --battery C0:FF:EE:00:00:01
    btscan --services 00:11:22:33:44:55
    \endcode

    On Linux it needs the BlueZ daemon (\c{sudo apt install bluez}) and an adapter that is powered on; see
    \l{Using Nt Bluetooth}. A Low Energy device must have been seen by a discovery before --battery can connect to it,
    so run a scan first.

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target btscan
    build/btscan
    \endcode

    \section1 Classes used

    QBluetoothAddress, QBluetoothDeviceDiscoveryAgent, QBluetoothDeviceInfo, QBluetoothLocalDevice,
    QBluetoothServiceDiscoveryAgent, QBluetoothServiceInfo, QBluetoothUuid, QCommandLineOption, QCommandLineParser,
    QCoreApplication, QLowEnergyCharacteristic, QLowEnergyController, QLowEnergyService, QTimer.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/bluetooth/btscan.cpp}{bluetooth/btscan.cpp}
*/

#include <QtBluetooth>
#include <QtCore>

#include <cstdio>

namespace {

void print(const QString &line) {
    std::printf("%s\n", qPrintable(line));
    std::fflush(stdout);
}

QString describe(const QBluetoothDeviceInfo &info) {
    QStringList kinds;
    if (info.coreConfigurations() & QBluetoothDeviceInfo::BaseRateCoreConfiguration)
        kinds << QStringLiteral("classic");
    if (info.coreConfigurations() & QBluetoothDeviceInfo::LowEnergyCoreConfiguration)
        kinds << QStringLiteral("LE");
    QString line =
        QStringLiteral("%1  %2  %3")
            .arg(info.address().toString(), info.name().isEmpty() ? QStringLiteral("(no name)") : info.name(),
                 kinds.join(QLatin1Char('+')));
    if (info.isCached())
        line += QStringLiteral("  remembered");
    else
        line += QStringLiteral("  %1 dBm").arg(info.rssi());
    QStringList services;
    const QList<QBluetoothUuid> uuids = info.serviceUuids();
    for (const QBluetoothUuid &uuid : uuids) {
        bool ok = false;
        const quint16 id = uuid.toUInt16(&ok);
        const QString name =
            ok ? QBluetoothUuid::serviceClassToString(static_cast<QBluetoothUuid::ServiceClassUuid>(id)) : QString();
        services << (name.isEmpty() ? uuid.toString(QUuid::WithoutBraces) : name);
    }
    if (!services.isEmpty())
        line += QStringLiteral("\n    services: ") + services.join(QStringLiteral(", "));
    const QList<quint16> manufacturers = info.manufacturerIds();
    for (quint16 id : manufacturers)
        line += QStringLiteral("\n    manufacturer 0x%1: %2")
                    .arg(id, 4, 16, QLatin1Char('0'))
                    .arg(QString::fromLatin1(info.manufacturerData(id).toHex(' ')));
    return line;
}

// Lists the adapters, then discovers for `seconds`.
int scan(QCoreApplication &app, int seconds, QBluetoothDeviceDiscoveryAgent::DiscoveryMethods methods) {
    const QList<QBluetoothHostInfo> adapters = QBluetoothLocalDevice::allDevices();
    if (adapters.isEmpty()) {
        print(QStringLiteral("No Bluetooth adapter: is BlueZ running (systemctl status bluetooth)?"));
        return 1;
    }
    for (const QBluetoothHostInfo &host : adapters)
        print(QStringLiteral("Adapter %1  %2").arg(host.address().toString(), host.name()));

    QBluetoothDeviceDiscoveryAgent agent;
    agent.setLowEnergyDiscoveryTimeout(seconds * 1000);
    int code = 0;
    QObject::connect(&agent, &QBluetoothDeviceDiscoveryAgent::deviceDiscovered,
                     [](const QBluetoothDeviceInfo &info) { print(describe(info)); });
    QObject::connect(&agent, &QBluetoothDeviceDiscoveryAgent::finished, &app, [&] {
        print(QStringLiteral("%1 devices").arg(agent.discoveredDevices().size()));
        app.quit();
    });
    QObject::connect(&agent, &QBluetoothDeviceDiscoveryAgent::errorOccurred, &app, [&] {
        print(QStringLiteral("Discovery failed: ") + agent.errorString());
        code = 1;
        app.quit();
    });
    QTimer::singleShot(0, &agent, [&] { agent.start(methods); });
    app.exec();
    return code;
}

// Connects to a Low Energy device and reads its battery level.
int battery(QCoreApplication &app, const QBluetoothAddress &address) {
    QBluetoothDeviceInfo device(address, QString(), 0);
    device.setCoreConfigurations(QBluetoothDeviceInfo::LowEnergyCoreConfiguration);
    QLowEnergyController *controller = QLowEnergyController::createCentral(device, &app);
    const QBluetoothUuid batteryService(QBluetoothUuid::ServiceClassUuid::BatteryService);
    const QBluetoothUuid batteryLevel(QBluetoothUuid::CharacteristicType::BatteryLevel);
    int code = 1;
    QObject::connect(controller, &QLowEnergyController::errorOccurred, &app, [&] {
        print(QStringLiteral("Failed: ") + controller->errorString());
        app.quit();
    });
    QObject::connect(controller, &QLowEnergyController::connected, controller, [controller] {
        print(QStringLiteral("Connected to %1, discovering services").arg(controller->remoteName()));
        controller->discoverServices();
    });
    QObject::connect(controller, &QLowEnergyController::discoveryFinished, &app, [&] {
        QLowEnergyService *service = controller->createServiceObject(batteryService, controller);
        if (!service) {
            print(QStringLiteral("The device has no battery service"));
            controller->disconnectFromDevice();
            app.quit();
            return;
        }
        QObject::connect(service, &QLowEnergyService::stateChanged, &app,
                         [&, service](QLowEnergyService::ServiceState s) {
                             if (s != QLowEnergyService::RemoteServiceDiscovered)
                                 return;
                             const QLowEnergyCharacteristic level = service->characteristic(batteryLevel);
                             if (level.isValid() && !level.value().isEmpty()) {
                                 print(QStringLiteral("Battery: %1%").arg(static_cast<quint8>(level.value().at(0))));
                                 code = 0;
                             } else {
                                 print(QStringLiteral("The battery level cannot be read"));
                             }
                             controller->disconnectFromDevice();
                             app.quit();
                         });
        service->discoverDetails();
    });
    controller->connectToDevice();
    app.exec();
    return code;
}

// Lists the services of a classic device from its SDP server.
int services(QCoreApplication &app, const QBluetoothAddress &address) {
    QBluetoothServiceDiscoveryAgent agent;
    agent.setRemoteAddress(address);
    int code = 0;
    QObject::connect(
        &agent, &QBluetoothServiceDiscoveryAgent::serviceDiscovered, [](const QBluetoothServiceInfo &info) {
            QString line = info.serviceName().isEmpty() ? QStringLiteral("(unnamed service)") : info.serviceName();
            if (info.socketProtocol() == QBluetoothServiceInfo::RfcommProtocol)
                line += QStringLiteral("  RFCOMM channel %1").arg(info.serverChannel());
            else if (info.socketProtocol() == QBluetoothServiceInfo::L2capProtocol)
                line += QStringLiteral("  L2CAP PSM 0x%1").arg(info.protocolServiceMultiplexer(), 0, 16);
            print(line);
        });
    QObject::connect(&agent, &QBluetoothServiceDiscoveryAgent::finished, &app, &QCoreApplication::quit);
    QObject::connect(&agent, &QBluetoothServiceDiscoveryAgent::errorOccurred, &app, [&] {
        print(QStringLiteral("Service discovery failed: ") + agent.errorString());
        code = 1;
        app.quit();
    });
    QTimer::singleShot(0, &agent, [&] { agent.start(QBluetoothServiceDiscoveryAgent::FullDiscovery); });
    app.exec();
    return code;
}

} // namespace

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("Lists Bluetooth devices, or reads one."));
    parser.addHelpOption();
    const QCommandLineOption time(QStringLiteral("time"), QStringLiteral("How long to scan, in seconds."),
                                  QStringLiteral("seconds"), QStringLiteral("10"));
    const QCommandLineOption le(QStringLiteral("le"), QStringLiteral("Look for Low Energy devices only."));
    const QCommandLineOption classic(QStringLiteral("classic"), QStringLiteral("Look for classic devices only."));
    const QCommandLineOption batteryOption(QStringLiteral("battery"),
                                           QStringLiteral("Read the battery level of a Low Energy device."),
                                           QStringLiteral("address"));
    const QCommandLineOption servicesOption(QStringLiteral("services"),
                                            QStringLiteral("List the services of a classic device."),
                                            QStringLiteral("address"));
    parser.addOptions({time, le, classic, batteryOption, servicesOption});
    parser.process(app);

    if (parser.isSet(batteryOption) || parser.isSet(servicesOption)) {
        const QBluetoothAddress address(parser.value(parser.isSet(batteryOption) ? batteryOption : servicesOption));
        if (address.isNull()) {
            print(QStringLiteral("Give the address as 00:11:22:33:44:55"));
            return 2;
        }
        return parser.isSet(batteryOption) ? battery(app, address) : services(app, address);
    }
    QBluetoothDeviceDiscoveryAgent::DiscoveryMethods methods =
        QBluetoothDeviceDiscoveryAgent::supportedDiscoveryMethods();
    if (parser.isSet(le))
        methods = QBluetoothDeviceDiscoveryAgent::LowEnergyMethod;
    else if (parser.isSet(classic))
        methods = QBluetoothDeviceDiscoveryAgent::ClassicMethod;
    return scan(app, qMax(1, parser.value(time).toInt()), methods);
}
