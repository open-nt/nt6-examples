// MIT License - see LICENSE
//
// Vehicle telemetry over DTLS: a vehicle sends a reading every second to a base station over UDP, encrypted with
// QDtls, and the base acknowledges each one. The base verifies every new vehicle with a QDtlsClientVerifier before it
// spends anything on a handshake, and serves any number of them. See "Network" in the documentation of QDtls.
//
//   dtls_telemetry base --cert base.pem --key base.key [--port 4433]
//   dtls_telemetry vehicle --ca base.pem [--host 127.0.0.1] [--port 4433] [--name localhost] [--count 5]
//   dtls_telemetry selftest --cert base.pem --key base.key     # both over the loopback interface; checks itself
//
// Make a certificate for a test with OpenSSL:
//   openssl req -x509 -newkey ec -pkeyopt ec_paramgen_curve:P-256 -nodes -days 30 -subj /CN=localhost \
//       -addext subjectAltName=DNS:localhost,IP:127.0.0.1 -keyout base.key -out base.pem
#include <QCommandLineParser>
#include <QCoreApplication>
#include <QDtls>
#include <QDtlsClientVerifier>
#include <QFile>
#include <QHash>
#include <QNetworkDatagram>
#include <QSslCertificate>
#include <QSslKey>
#include <QTimer>
#include <QUdpSocket>

#include <cstdio>
#include <functional>
#include <memory>

// The base station: one QDtls per vehicle, keyed by its address and port.
class Base {
public:
  Base(const QSslConfiguration &configuration, quint16 port) : m_configuration(configuration) {
    if (!m_socket.bind(QHostAddress::Any, port))
      std::fprintf(stderr, "base: cannot bind port %u: %s\n", unsigned(port),
                   qPrintable(m_socket.errorString()));
    QObject::connect(&m_socket, &QUdpSocket::readyRead, [this] { read(); });
  }

  quint16 port() const { return m_socket.localPort(); }
  int readings() const { return m_readings; }

private:
  void read() {
    while (m_socket.hasPendingDatagrams()) {
      const QNetworkDatagram d = m_socket.receiveDatagram();
      const QString key = d.senderAddress().toString() + QLatin1Char(':') +
                          QString::number(d.senderPort());
      auto it = m_vehicles.find(key);
      if (it == m_vehicles.end()) {
        // A vehicle that we do not know yet proves its address first: no state is kept until it has.
        if (!m_verifier.verifyClient(&m_socket, d.data(), d.senderAddress(), quint16(d.senderPort())))
          continue;
        auto dtls = std::make_shared<QDtls>(QSslSocket::SslServerMode);
        dtls->setDtlsConfiguration(m_configuration);
        dtls->setPeer(d.senderAddress(), quint16(d.senderPort()));
        QDtls *raw = dtls.get();
        QObject::connect(raw, &QDtls::handshakeTimeout, [this, raw] { raw->handleTimeout(&m_socket); });
        dtls->doHandshake(&m_socket, m_verifier.verifiedHello());
        m_vehicles.insert(key, dtls);
        continue;
      }
      QDtls *dtls = it->get();
      if (!dtls->isConnectionEncrypted()) {
        if (!dtls->doHandshake(&m_socket, d.data()))
          m_vehicles.erase(it);
        else if (dtls->isConnectionEncrypted())
          std::printf("base: %s connected with %s\n", qPrintable(key),
                      qPrintable(dtls->sessionCipher().name()));
        continue;
      }
      const QByteArray reading = dtls->decryptDatagram(&m_socket, d.data());
      if (dtls->dtlsError() == QDtlsError::RemoteClosedConnectionError) {
        std::printf("base: %s signed off\n", qPrintable(key));
        m_vehicles.erase(it);
        continue;
      }
      if (reading.isEmpty())
        continue;
      ++m_readings;
      std::printf("base: %s: %s\n", qPrintable(key), reading.constData());
      const QByteArray sequence = reading.left(reading.indexOf(' '));
      dtls->writeDatagramEncrypted(&m_socket, "ack " + sequence);
    }
  }

  QSslConfiguration m_configuration;
  QUdpSocket m_socket;
  QDtlsClientVerifier m_verifier;
  QHash<QString, std::shared_ptr<QDtls>> m_vehicles;
  int m_readings = 0;
};

// A vehicle: handshakes with the base, sends `count` readings and signs off.
class Vehicle {
public:
  Vehicle(const QSslConfiguration &configuration, const QHostAddress &host, quint16 port,
          const QString &name, int count)
      : m_count(count) {
    // QHostAddress() around the special address: Nt's bind() would otherwise read the enumerator as a port.
    m_socket.bind(QHostAddress(host.protocol() == QAbstractSocket::IPv6Protocol ? QHostAddress::AnyIPv6
                                                                                : QHostAddress::AnyIPv4),
                  0);
    m_dtls.setPeer(host, port, name);
    m_dtls.setDtlsConfiguration(configuration);
    QObject::connect(&m_socket, &QUdpSocket::readyRead, [this] { read(); });
    QObject::connect(&m_dtls, &QDtls::handshakeTimeout, [this] {
      if (!m_dtls.handleTimeout(&m_socket))
        finish(false);
    });
    m_send.setInterval(1000);
    QObject::connect(&m_send, &QTimer::timeout, [this] { send(); });
  }

  void start() {
    if (!m_dtls.doHandshake(&m_socket))
      fail();
  }
  int acknowledged() const { return m_acknowledged; }
  std::function<void(bool)> finished;

private:
  void read() {
    while (m_socket.hasPendingDatagrams()) {
      const QByteArray d = m_socket.receiveDatagram().data();
      if (!m_dtls.isConnectionEncrypted()) {
        if (!m_dtls.doHandshake(&m_socket, d))
          return fail();
        if (m_dtls.isConnectionEncrypted()) {
          std::printf("vehicle: connected, %s\n",
                      m_dtls.sessionProtocol() == QSsl::DtlsV1_2 ? "DTLS 1.2" : "DTLS");
          send();
          m_send.start();
        }
        continue;
      }
      const QByteArray answer = m_dtls.decryptDatagram(&m_socket, d);
      if (answer.startsWith("ack ")) {
        ++m_acknowledged;
        std::printf("vehicle: %s\n", answer.constData());
        if (m_acknowledged == m_count) {
          m_dtls.shutdown(&m_socket);
          finish(true);
        }
      }
    }
  }

  void send() {
    if (m_sent == m_count) {
      m_send.stop();
      return;
    }
    ++m_sent;
    // A made-up position and speed; a real vehicle reads its GNSS receiver.
    const QByteArray reading = QByteArray::number(m_sent) + " lat=-27.5" + QByteArray::number(m_sent) +
                               " lon=152.98 speed=" + QByteArray::number(40 + m_sent);
    m_dtls.writeDatagramEncrypted(&m_socket, reading);
  }

  void fail() {
    std::fprintf(stderr, "vehicle: %s\n", qPrintable(m_dtls.dtlsErrorString()));
    for (const QSslError &e : m_dtls.peerVerificationErrors())
      std::fprintf(stderr, "  %s\n", qPrintable(e.errorString()));
    finish(false);
  }

  void finish(bool ok) {
    m_send.stop();
    if (finished)
      finished(ok);
  }

  QUdpSocket m_socket;
  QDtls m_dtls{QSslSocket::SslClientMode};
  QTimer m_send;
  int m_count;
  int m_sent = 0;
  int m_acknowledged = 0;
};

static QByteArray readFile(const QString &path) {
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly)) {
    std::fprintf(stderr, "cannot read %s\n", qPrintable(path));
    return QByteArray();
  }
  return f.readAll();
}

static QSslConfiguration baseConfiguration(const QString &cert, const QString &key) {
  QSslConfiguration c = QSslConfiguration::defaultDtlsConfiguration();
  c.setLocalCertificate(QSslCertificate(readFile(cert)));
  c.setPrivateKey(QSslKey(readFile(key), QSsl::Ec));
  return c;
}

static QSslConfiguration vehicleConfiguration(const QString &ca) {
  QSslConfiguration c = QSslConfiguration::defaultDtlsConfiguration();
  c.setCaCertificates(QSslCertificate::fromData(readFile(ca)));
  return c;
}

int main(int argc, char **argv) {
  QCoreApplication app(argc, argv);
  QCommandLineParser parser;
  parser.setApplicationDescription(QStringLiteral("Vehicle telemetry over DTLS"));
  parser.addHelpOption();
  parser.addPositionalArgument(QStringLiteral("mode"), QStringLiteral("base, vehicle or selftest"));
  const QCommandLineOption cert(QStringLiteral("cert"), QStringLiteral("Certificate of the base."),
                                QStringLiteral("file"));
  const QCommandLineOption key(QStringLiteral("key"), QStringLiteral("Private key of the base."),
                               QStringLiteral("file"));
  const QCommandLineOption ca(QStringLiteral("ca"), QStringLiteral("Certificate that a vehicle trusts."),
                              QStringLiteral("file"));
  const QCommandLineOption host(QStringLiteral("host"), QStringLiteral("Address of the base."),
                                QStringLiteral("address"), QStringLiteral("127.0.0.1"));
  const QCommandLineOption port(QStringLiteral("port"), QStringLiteral("UDP port of the base."),
                                QStringLiteral("port"), QStringLiteral("4433"));
  const QCommandLineOption name(QStringLiteral("name"), QStringLiteral("Name in the base's certificate."),
                                QStringLiteral("name"), QStringLiteral("localhost"));
  const QCommandLineOption count(QStringLiteral("count"), QStringLiteral("Readings to send."),
                                 QStringLiteral("n"), QStringLiteral("5"));
  parser.addOptions({cert, key, ca, host, port, name, count});
  parser.process(app);
  const QString mode = parser.positionalArguments().value(0);

  if (mode == QLatin1String("base")) {
    Base base(baseConfiguration(parser.value(cert), parser.value(key)), quint16(parser.value(port).toUInt()));
    std::printf("base: listening on UDP port %u\n", unsigned(base.port()));
    return app.exec();
  }
  if (mode == QLatin1String("vehicle")) {
    Vehicle vehicle(vehicleConfiguration(parser.value(ca)), QHostAddress(parser.value(host)),
                    quint16(parser.value(port).toUInt()), parser.value(name), parser.value(count).toInt());
    vehicle.finished = [](bool ok) { QCoreApplication::exit(ok ? 0 : 1); };
    vehicle.start();
    return app.exec();
  }
  if (mode == QLatin1String("selftest")) {
    Base base(baseConfiguration(parser.value(cert), parser.value(key)), 0);
    Vehicle vehicle(vehicleConfiguration(parser.value(cert)), QHostAddress::LocalHost, base.port(),
                    QStringLiteral("localhost"), 3);
    bool passed = false;
    vehicle.finished = [&](bool ok) {
      passed = ok && vehicle.acknowledged() == 3;
      QTimer::singleShot(200, &app, &QCoreApplication::quit); // lets the base read the sign-off
    };
    QTimer::singleShot(20000, &app, &QCoreApplication::quit);
    vehicle.start();
    app.exec();
    passed = passed && base.readings() == 3;
    std::puts(passed ? "dtls_telemetry selftest: PASS" : "dtls_telemetry selftest: FAIL");
    return passed ? 0 : 1;
  }
  parser.showHelp(1);
}
