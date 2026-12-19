// MIT License - see LICENSE
//
// The thermostat server and a client in one program, over a local socket: the
// client turns the heating on and raises the target, the room warms up to it,
// and the client reads the average back. It checks itself and quits. See "Using
// Nt Remote Objects" in the documentation.
#define THERMOSTAT_MERGED
#include "rep_thermostat_merged.h"
#include "thermostat.h"

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QRemoteObjectDynamicReplica>
#include <QRemoteObjectHost>
#include <QRemoteObjectNode>
#include <QTimer>

#include <cmath>
#include <cstdio>
#include <functional>
#include <memory>

static bool waitFor(const std::function<bool()> &done, int ms = 10000) {
  QElapsedTimer timer;
  timer.start();
  while (!done()) {
    if (timer.elapsed() > ms)
      return false;
    QEventLoop loop;
    QTimer::singleShot(10, &loop, &QEventLoop::quit);
    loop.exec();
  }
  return true;
}

int main(int argc, char **argv) {
  QCoreApplication app(argc, argv);
  const QUrl address(QStringLiteral("local:nt-thermostat-%1")
                         .arg(QCoreApplication::applicationPid()));
  int failures = 0;
  auto check = [&failures](bool ok, const char *what) {
    std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok)
      ++failures;
  };

  QRemoteObjectHost host(address);
  Thermostat thermostat;
  host.enableRemoting(&thermostat);

  QRemoteObjectNode node;
  node.connectToNode(address);
  std::unique_ptr<ThermostatReplica> replica(node.acquire<ThermostatReplica>());
  check(replica->state() == QRemoteObjectReplica::Default &&
            replica->target() == 21.0,
        "the replica starts with the defaults of thermostat.rep");
  check(replica->waitForSource(5000), "the replica finds its source");

  replica->pushMode(ThermostatReplica::Heat);
  replica->setTarget(23.0);
  check(waitFor([&] {
          return thermostat.mode() == ThermostatSource::Heat &&
                 thermostat.target() == 23.0;
        }),
        "the source takes the mode and the target");
  check(waitFor([&] { return replica->temperature() == 23.0; }),
        "the room warms up to the target");

  QRemoteObjectPendingReply<double> average = replica->average();
  check(average.waitForFinished(5000) && average.returnValue() > 20.0 &&
            average.returnValue() <= 23.0,
        "the average comes back from the source");

  replica->boost(3);
  check(waitFor([&] { return replica->target() == 25.0; }),
        "a boost raises the target");
  check(waitFor([&] { return replica->target() == 23.0; }),
        "and the target drops back after it");

  // A dynamic replica needs no .rep file.
  std::unique_ptr<QRemoteObjectDynamicReplica> dynamic(
      node.acquireDynamic(QStringLiteral("Thermostat")));
  check(dynamic->waitForSource(5000) && waitFor([&] {
          return std::fabs(dynamic->property("temperature").toDouble() -
                           thermostat.temperature()) < 1e-9;
        }),
        "a dynamic replica reads the same temperature");

  std::printf(failures ? "%d check(s) failed\n" : "all checks passed\n",
              failures);
  return failures ? 1 : 0;
}
