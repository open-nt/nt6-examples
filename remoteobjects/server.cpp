// MIT License - see LICENSE
//
// Shares a thermostat with Nt Remote Objects. Run thermostat_client, on this
// machine or another, to follow and set it. The address is the first argument,
// tcp://0.0.0.0:9999 by default; local:thermostat works on one machine. See
// "Using Nt Remote Objects" in the documentation.
#include "thermostat.h"

#include <QCoreApplication>
#include <QRemoteObjectHost>
#include <QUrl>

#include <cstdio>

int main(int argc, char **argv) {
  QCoreApplication app(argc, argv);
  const QUrl address(argc > 1 ? QString::fromLocal8Bit(argv[1])
                              : QStringLiteral("tcp://0.0.0.0:9999"));

  QRemoteObjectHost host;
  if (!host.setHostUrl(address)) {
    std::fprintf(stderr, "Cannot listen at %s\n",
                 qPrintable(address.toString()));
    return 1;
  }
  Thermostat thermostat;
  host.enableRemoting(
      &thermostat); // shared as "Thermostat", the type in thermostat.rep
  QObject::connect(&thermostat, &ThermostatSource::targetChanged,
                   [](double target) { std::printf("target %.1f\n", target); });
  QObject::connect(&thermostat, &ThermostatSource::modeChanged,
                   [](ThermostatSource::Mode mode) {
                     static const char *const names[] = {"off", "heat", "cool"};
                     std::printf("mode %s\n", names[mode]);
                   });
  std::printf("Sharing the thermostat at %s\n",
              qPrintable(host.hostUrl().toString()));
  return app.exec();
}
