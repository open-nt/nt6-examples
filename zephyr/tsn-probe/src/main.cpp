// MIT License - see LICENSE
//
// A TSN probe: answers QTsnDiagnosticsClient, and so Nt TSN Planner's Diagnostics tab, over UDP. Each request is
// printed on the console as it is handled.
#include <QtCore/QCoreApplication>
#include <QtCore/QThread>
#include <QtNetwork/QHostAddress>
#include <QtNetwork/QNetworkInterface>
#include <QtTsn/QTsnDiagnosticsServer>
#include <QtTsn/QTsnInterface>

#include <cstdio>

namespace {

// The board's IPv4 address, once DHCP or link-local addressing has given it one.
QHostAddress waitForAddress(int seconds) {
    for (int i = 0; i < seconds * 10; ++i) {
        for (const QHostAddress &a : QNetworkInterface::allAddresses()) {
            if (a.protocol() == QAbstractSocket::IPv4Protocol && !a.isLoopback())
                return a;
        }
        QThread::msleep(100);
    }
    return QHostAddress();
}

} // namespace

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    std::printf("\nNt TSN probe\n");

    const QStringList names = QTsnInterface::interfaceNames();
    if (names.isEmpty()) {
        std::printf("no network interface\n");
        return 1;
    }
    QTsnDiagnosticsServer server;
    server.setInterfaceName(names.first());
    server.setMaximumCycles(100000);
    QObject::connect(&server, &QTsnDiagnosticsServer::requestHandled, [](const QString &request, bool ok) {
        std::printf("request %-10s %s\n", request.toUtf8().constData(), ok ? "ok" : "refused");
    });

    if (!server.listen(QHostAddress::AnyIPv4)) {
        std::printf("listen: %s\n", server.errorString().toUtf8().constData());
        return 1;
    }
    const QHostAddress address = waitForAddress(60);
    std::printf("interface %s, listening on %s port %u\n", names.first().toUtf8().constData(),
                address.isNull() ? "(no address yet)" : address.toString().toUtf8().constData(),
                unsigned(server.serverPort()));
    return app.exec();
}
