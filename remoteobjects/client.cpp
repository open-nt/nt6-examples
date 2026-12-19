// MIT License - see LICENSE
//
// Follows the thermostat of thermostat_server through a replica, turns the
// heating on, raises the target and asks for the average temperature. The
// address of the server is the first argument, tcp://127.0.0.1:9999 by default.
// See "Using Nt Remote Objects" in the documentation.
#include "rep_thermostat_replica.h"

#include <QCoreApplication>
#include <QRemoteObjectNode>
#include <QRemoteObjectPendingCallWatcher>
#include <QTimer>
#include <QUrl>

#include <cstdio>
#include <memory>

int main(int argc, char **argv) {
  QCoreApplication app(argc, argv);
  const QUrl address(argc > 1 ? QString::fromLocal8Bit(argv[1])
                              : QStringLiteral("tcp://127.0.0.1:9999"));

  QRemoteObjectNode node;
  node.connectToNode(address);
  std::unique_ptr<ThermostatReplica> thermostat(
      node.acquire<ThermostatReplica>());

  QObject::connect(thermostat.get(), &ThermostatReplica::temperatureChanged,
                   [](double t) { std::printf("temperature %.1f\n", t); });
  QObject::connect(thermostat.get(), &ThermostatReplica::alarm,
                   [](const QString &message) {
                     std::printf("alarm: %s\n", qPrintable(message));
                   });
  QObject::connect(
      thermostat.get(), &QRemoteObjectReplica::stateChanged,
      [](QRemoteObjectReplica::State state, QRemoteObjectReplica::State) {
        if (state == QRemoteObjectReplica::Suspect)
          std::printf("lost the server; waiting for it to come back\n");
      });
  QObject::connect(thermostat.get(), &QRemoteObjectReplica::initialized, [&] {
    std::printf("connected: %.1f degrees, target %.1f\n",
                thermostat->temperature(), thermostat->target());
    thermostat->pushMode(
        ThermostatReplica::Heat); // READPUSH: asks the source to set it
    thermostat->setTarget(23.0);  // READWRITE: writes the source's property
    QTimer::singleShot(2000, thermostat.get(), [&] {
      auto *watcher =
          new QRemoteObjectPendingCallWatcher(thermostat->average(), &app);
      QObject::connect(watcher, &QRemoteObjectPendingCallWatcher::finished,
                       [](QRemoteObjectPendingCallWatcher *w) {
                         std::printf("average of the last readings %.2f\n",
                                     w->returnValue().toDouble());
                         w->deleteLater();
                       });
    });
  });
  std::printf("Looking for the thermostat at %s\n",
              qPrintable(address.toString()));
  return app.exec();
}
