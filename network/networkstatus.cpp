// MIT License - see LICENSE
//
// Prints whether this machine can reach the network and through what, and each change as it happens, with
// QNetworkInformation. Pull a cable, or turn Wi-Fi off, while it runs. With --once it prints the state and quits.
//
//   network_status [--once]
#include <QCoreApplication>
#include <QMetaEnum>
#include <QNetworkInformation>
#include <QStringList>

#include <cstdio>

template <typename Enum> static const char *name(Enum value) {
  return QMetaEnum::fromType<Enum>().valueToKey(int(value));
}

int main(int argc, char **argv) {
  QCoreApplication app(argc, argv);
  const bool once = app.arguments().contains(QStringLiteral("--once"));

  if (!QNetworkInformation::loadDefaultBackend()) {
    std::printf("No backend can tell the state of the network here (backends of this build: %s)\n",
                qPrintable(QNetworkInformation::availableBackends().join(QStringLiteral(", "))));
    return 0;
  }
  QNetworkInformation *info = QNetworkInformation::instance();
  std::printf("backend %s: %s, through %s\n", qPrintable(info->backendName()), name(info->reachability()),
              name(info->transportMedium()));
  if (once)
    return 0;

  QObject::connect(info, &QNetworkInformation::reachabilityChanged,
                   [](QNetworkInformation::Reachability r) { std::printf("now %s\n", name(r)); });
  QObject::connect(info, &QNetworkInformation::transportMediumChanged,
                   [](QNetworkInformation::TransportMedium m) { std::printf("now through %s\n", name(m)); });
  return app.exec();
}
