// MIT License - see LICENSE
/*!
    \page web-client.html
    \title Web Client
    \brief Downloads with a disk cache, saved cookies and a proxy, multipart uploads and DNS lookups.

    A small command-line web client built on QNetworkAccessManager, and a DNS tool built on QDnsLookup:

    \badcode
    web_client get https://example.com/ --cache /tmp/web-cache --cookies /tmp/cookies.txt
    web_client get http://example.com/ --proxy http://proxy.example.com:3128
    web_client upload https://httpbin.org/post notes.txt photo.jpg
    web_client dns MX example.com
    web_client dns SRV _xmpp-client._tcp.example.com --server 9.9.9.9
    web_client selftest
    \endcode

    \c get keeps responses in a QNetworkDiskCache, so a second run is answered from the disk while the response is
    fresh, and revalidated with the server (\c{304 Not Modified}) when it is not. The cookies of the
    QNetworkCookieJar are written to a file and read back on the next run. Without \c --proxy the proxy comes from
    the \c http_proxy, \c https_proxy and \c no_proxy environment variables
    (QNetworkProxyFactory::setUseSystemConfiguration()).

    \c upload sends the files as a \c multipart/form-data QHttpMultiPart. \c dns asks the system's name servers, or
    the one given, for any type of record. \c selftest runs all of it against servers on the loopback interface
    and checks the results; it is the test that \c ctest runs.

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}); this one needs an Nt
    released after 6.4:

    \badcode
    cmake --build build --target web_client
    build/web_client selftest
    \endcode

    \section1 Classes used

    QAuthenticator, QCoreApplication, QDnsLookup, QDnsMailExchangeRecord, QDnsServiceRecord, QFile, QHttpMultiPart,
    QHttpPart, QNetworkAccessManager, QNetworkCookie, QNetworkCookieJar, QNetworkDiskCache, QNetworkProxy,
    QNetworkProxyFactory, QNetworkReply, QNetworkRequest, QTcpServer, QUdpSocket.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/network/webclient.cpp}{network/webclient.cpp}
*/
#include <QtCore>
#include <QtNetwork>

#include <cstdio>
#include <functional>
#include <memory>

// A cookie jar that is saved to a file, one Set-Cookie line per cookie, and read back.
class SavedCookieJar : public QNetworkCookieJar {
public:
  explicit SavedCookieJar(const QString &fileName) : m_fileName(fileName) {
    QFile file(m_fileName);
    if (file.open(QIODevice::ReadOnly))
      setAllCookies(QNetworkCookie::parseCookies(file.readAll()));
  }
  ~SavedCookieJar() override {
    if (m_fileName.isEmpty())
      return;
    QFile file(m_fileName);
    if (!file.open(QIODevice::WriteOnly))
      return;
    for (const QNetworkCookie &cookie : allCookies()) {
      if (!cookie.isSessionCookie() && cookie.expirationDate() > QDateTime::currentDateTimeUtc())
        file.write(cookie.toRawForm() + '\n');
    }
  }

private:
  QString m_fileName;
};

// Runs a reply to the end and returns its body; prints where it came from.
static QByteArray run(QNetworkReply *reply, bool verbose = true) {
  QEventLoop loop;
  QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
  if (!reply->isFinished())
    loop.exec();
  const QByteArray body = reply->readAll();
  if (verbose) {
    std::fprintf(stderr, "%d %s, %lld bytes%s\n", reply->httpStatusCode(), reply->httpReasonPhrase().constData(),
                 static_cast<long long>(body.size()),
                 reply->attribute(QNetworkRequest::SourceIsFromCacheAttribute).toBool() ? ", from the cache" : "");
    if (reply->error() != QNetworkReply::NoError)
      std::fprintf(stderr, "error: %s\n", qPrintable(reply->errorString()));
  }
  return body;
}

static QHttpMultiPart *formFromFiles(const QStringList &paths) {
  auto *form = new QHttpMultiPart(QHttpMultiPart::FormDataType);
  for (const QString &path : paths) {
    auto *file = new QFile(path, form); // deleted with the form
    if (!file->open(QIODevice::ReadOnly)) {
      std::fprintf(stderr, "cannot read %s\n", qPrintable(path));
      continue;
    }
    QHttpPart part;
    part.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/octet-stream"));
    part.setHeader(QNetworkRequest::ContentDispositionHeader,
                   QStringLiteral("form-data; name=\"file\"; filename=\"%1\"").arg(QFileInfo(path).fileName()));
    part.setBodyDevice(file);
    form->append(part);
  }
  return form;
}

static void printRecords(const QDnsLookup &dns) {
  for (const QDnsHostAddressRecord &r : dns.hostAddressRecords())
    std::printf("%s\t%u\tA/AAAA\t%s\n", qPrintable(r.name()), r.timeToLive(), qPrintable(r.value().toString()));
  for (const QDnsDomainNameRecord &r : dns.canonicalNameRecords())
    std::printf("%s\t%u\tCNAME\t%s\n", qPrintable(r.name()), r.timeToLive(), qPrintable(r.value()));
  for (const QDnsMailExchangeRecord &r : dns.mailExchangeRecords())
    std::printf("%s\t%u\tMX\t%u %s\n", qPrintable(r.name()), r.timeToLive(), unsigned(r.preference()),
                qPrintable(r.exchange()));
  for (const QDnsServiceRecord &r : dns.serviceRecords())
    std::printf("%s\t%u\tSRV\t%u %u %u %s\n", qPrintable(r.name()), r.timeToLive(), unsigned(r.priority()),
                unsigned(r.weight()), unsigned(r.port()), qPrintable(r.target()));
  for (const QDnsTextRecord &r : dns.textRecords())
    std::printf("%s\t%u\tTXT\t%s\n", qPrintable(r.name()), r.timeToLive(), r.values().join(QByteArray(" ")).constData());
  for (const QDnsDomainNameRecord &r : dns.nameServerRecords())
    std::printf("%s\t%u\tNS\t%s\n", qPrintable(r.name()), r.timeToLive(), qPrintable(r.value()));
  for (const QDnsDomainNameRecord &r : dns.pointerRecords())
    std::printf("%s\t%u\tPTR\t%s\n", qPrintable(r.name()), r.timeToLive(), qPrintable(r.value()));
}

static int lookup(const QString &type, const QString &name, const QHostAddress &server, quint16 port) {
  const int value = QMetaEnum::fromType<QDnsLookup::Type>().keyToValue(type.toUpper().toLatin1().constData());
  if (value < 0) {
    std::fprintf(stderr, "unknown record type %s\n", qPrintable(type));
    return 2;
  }
  QDnsLookup dns(QDnsLookup::Type(value), name, server, port);
  QEventLoop loop;
  QObject::connect(&dns, &QDnsLookup::finished, &loop, &QEventLoop::quit);
  dns.lookup();
  loop.exec();
  if (dns.error() != QDnsLookup::NoError) {
    std::fprintf(stderr, "%s\n", qPrintable(dns.errorString()));
    return 1;
  }
  printRecords(dns);
  return 0;
}

// ---- selftest: a web server and a name server on the loopback interface

static int g_failures = 0;
static void expect(bool ok, const char *what) {
  std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
  if (!ok)
    ++g_failures;
}

class LocalWebServer : public QObject {
public:
  LocalWebServer() {
    m_server.listen(QHostAddress::LocalHost);
    connect(&m_server, &QTcpServer::newConnection, this, [this] {
      QTcpSocket *s = m_server.nextPendingConnection();
      auto in = std::make_shared<QByteArray>();
      connect(s, &QIODevice::readyRead, s, [this, s, in] {
        *in += s->readAll();
        const qsizetype end = in->indexOf("\r\n\r\n");
        if (end < 0)
          return;
        const QByteArray head = in->left(end).toLower();
        const qsizetype at = head.indexOf("content-length:");
        const qsizetype length = at < 0 ? 0 : head.mid(at + 15).split('\r').first().trimmed().toLongLong();
        if (in->size() < end + 4 + length)
          return;
        requests.append(*in);
        s->write(answer(*in));
        s->disconnectFromHost();
      });
    });
  }
  QString url(const char *path) const {
    return QStringLiteral("http://127.0.0.1:%1%2").arg(m_server.serverPort()).arg(QString::fromLatin1(path));
  }
  QList<QByteArray> requests;

private:
  static QByteArray answer(const QByteArray &request) {
    QByteArray body, headers;
    if (request.startsWith("GET /page ")) {
      body = "<h1>Hello</h1>";
      headers = "Cache-Control: max-age=300\r\nSet-Cookie: visitor=42; Path=/; Max-Age=3600\r\n";
    } else if (request.startsWith("GET /news ")) {
      if (request.contains("If-None-Match: \"v7\""))
        return "HTTP/1.1 304 Not Modified\r\nETag: \"v7\"\r\n\r\n";
      body = "today's news";
      headers = "ETag: \"v7\"\r\nCache-Control: no-cache\r\n";
    } else if (request.startsWith("POST /upload ")) {
      body = request.contains("multipart/form-data; boundary=") ? "received" : "not multipart";
    }
    return "HTTP/1.1 200 OK\r\n" + headers + "Content-Length: " + QByteArray::number(body.size()) + "\r\n\r\n" + body;
  }
  QTcpServer m_server;
};

// Answers every query for an MX record with two mail exchanges.
class LocalNameServer : public QObject {
public:
  LocalNameServer() {
    m_socket.bind(QHostAddress::LocalHost, 0);
    connect(&m_socket, &QIODevice::readyRead, this, [this] {
      while (m_socket.hasPendingDatagrams()) {
        const QNetworkDatagram query = m_socket.receiveDatagram();
        QByteArray reply = query.data().left(2) + QByteArray("\x81\x80\x00\x01\x00\x02\x00\x00\x00\x00", 10);
        reply += query.data().mid(12);
        // Two MX records owned by the question's name (a pointer to offset 12): preference 20 and 10.
        reply += QByteArray("\xc0\x0c\x00\x0f\x00\x01\x00\x00\x0e\x10\x00\x09\x00\x14\x04mail\xc0\x0c", 21);
        reply += QByteArray("\xc0\x0c\x00\x0f\x00\x01\x00\x00\x0e\x10\x00\x07\x00\x0a\x02mx\xc0\x0c", 19);
        m_socket.writeDatagram(reply, query.senderAddress(), quint16(query.senderPort()));
      }
    });
  }
  quint16 port() const { return m_socket.localPort(); }

private:
  QUdpSocket m_socket;
};

static int selftest() {
  QTemporaryDir dir;
  LocalWebServer web;
  QNetworkAccessManager manager;
  manager.setProxy(QNetworkProxy(QNetworkProxy::NoProxy));
  auto *cache = new QNetworkDiskCache;
  cache->setCacheDirectory(dir.filePath(QStringLiteral("cache")));
  manager.setCache(cache);
  manager.setCookieJar(new SavedCookieJar(dir.filePath(QStringLiteral("cookies.txt"))));

  std::unique_ptr<QNetworkReply> reply(manager.get(QNetworkRequest(QUrl(web.url("/page")))));
  expect(run(reply.get(), false) == "<h1>Hello</h1>", "a page is downloaded");
  reply.reset(manager.get(QNetworkRequest(QUrl(web.url("/page")))));
  expect(run(reply.get(), false) == "<h1>Hello</h1>" && web.requests.size() == 1 &&
             reply->attribute(QNetworkRequest::SourceIsFromCacheAttribute).toBool(),
         "a fresh page comes from the disk cache");

  reply.reset(manager.get(QNetworkRequest(QUrl(web.url("/news")))));
  run(reply.get(), false);
  reply.reset(manager.get(QNetworkRequest(QUrl(web.url("/news")))));
  expect(run(reply.get(), false) == "today's news" && web.requests.last().contains("If-None-Match: \"v7\"") &&
             reply->attribute(QNetworkRequest::SourceIsFromCacheAttribute).toBool(),
         "a stale page is revalidated and answered from the cache after a 304");
  expect(web.requests.last().contains("Cookie: visitor=42"), "the cookie the server set is sent back");

  // The jar writes its file when it is destroyed; a new jar reads the cookie back.
  delete manager.cookieJar();
  manager.setCookieJar(new SavedCookieJar(dir.filePath(QStringLiteral("cookies.txt"))));
  expect(manager.cookieJar()->cookiesForUrl(QUrl(web.url("/"))).size() == 1, "the cookie survives in its file");

  QTemporaryFile upload;
  upload.open();
  upload.write("some notes");
  upload.flush();
  QHttpMultiPart *form = formFromFiles({upload.fileName()});
  reply.reset(manager.post(QNetworkRequest(QUrl(web.url("/upload"))), form));
  form->setParent(reply.get());
  expect(run(reply.get(), false) == "received" && web.requests.last().contains("some notes"),
         "a file is uploaded as multipart/form-data");

  LocalNameServer names;
  QDnsLookup dns(QDnsLookup::MX, QStringLiteral("example.test"), QHostAddress::LocalHost, names.port());
  QEventLoop loop;
  QObject::connect(&dns, &QDnsLookup::finished, &loop, &QEventLoop::quit);
  dns.lookup();
  loop.exec();
  expect(dns.error() == QDnsLookup::NoError && dns.mailExchangeRecords().size() == 2 &&
             dns.mailExchangeRecords().first().exchange() == QStringLiteral("mx.example.test"),
         "MX records come sorted by preference");

  std::printf(g_failures ? "%d check(s) failed\n" : "all checks passed\n", g_failures);
  return g_failures ? 1 : 0;
}

int main(int argc, char **argv) {
  QCoreApplication app(argc, argv);
  QCommandLineParser parser;
  parser.setApplicationDescription(QStringLiteral("A web client and DNS tool built on Nt Network."));
  parser.addHelpOption();
  parser.addPositionalArgument(QStringLiteral("command"), QStringLiteral("get, upload, dns or selftest"));
  const QCommandLineOption cacheOption(QStringLiteral("cache"), QStringLiteral("Directory of the disk cache."),
                                       QStringLiteral("dir"));
  const QCommandLineOption cookiesOption(QStringLiteral("cookies"), QStringLiteral("File the cookies are kept in."),
                                         QStringLiteral("file"));
  const QCommandLineOption proxyOption(QStringLiteral("proxy"),
                                       QStringLiteral("Proxy URL: http://host:port or socks5://host:port."),
                                       QStringLiteral("url"));
  const QCommandLineOption serverOption(QStringLiteral("server"), QStringLiteral("Name server for dns."),
                                        QStringLiteral("address"));
  parser.addOptions({cacheOption, cookiesOption, proxyOption, serverOption});
  parser.process(app);
  const QStringList args = parser.positionalArguments();
  const QString command = args.value(0);

  if (command == QStringLiteral("selftest"))
    return selftest();
  if (command == QStringLiteral("dns") && args.size() == 3) {
    const QHostAddress server(parser.value(serverOption));
    return lookup(args.at(1), args.at(2), server, 0);
  }
  if ((command != QStringLiteral("get") && command != QStringLiteral("upload")) || args.size() < 2)
    parser.showHelp(2);

  QNetworkAccessManager manager;
  if (parser.isSet(cacheOption)) {
    auto *cache = new QNetworkDiskCache;
    cache->setCacheDirectory(parser.value(cacheOption));
    manager.setCache(cache);
  }
  if (parser.isSet(cookiesOption))
    manager.setCookieJar(new SavedCookieJar(parser.value(cookiesOption)));
  if (parser.isSet(proxyOption)) {
    const QUrl proxy(parser.value(proxyOption));
    const bool socks = proxy.scheme().startsWith(QStringLiteral("socks"));
    manager.setProxy(QNetworkProxy(socks ? QNetworkProxy::Socks5Proxy : QNetworkProxy::HttpProxy, proxy.host(),
                                   quint16(proxy.port(socks ? 1080 : 8080)), proxy.userName(), proxy.password()));
  } else {
    QNetworkProxyFactory::setUseSystemConfiguration(true);
  }
  QObject::connect(&manager, &QNetworkAccessManager::proxyAuthenticationRequired,
                   [](const QNetworkProxy &proxy, QAuthenticator *) {
                     std::fprintf(stderr, "the proxy %s asks for credentials: give them in --proxy\n",
                                  qPrintable(proxy.hostName()));
                   });

  const QNetworkRequest request{QUrl(args.at(1))};
  std::unique_ptr<QNetworkReply> reply;
  if (command == QStringLiteral("get")) {
    reply.reset(manager.get(request));
  } else {
    QHttpMultiPart *form = formFromFiles(args.mid(2));
    reply.reset(manager.post(request, form));
    form->setParent(reply.get());
  }
  const QByteArray body = run(reply.get());
  std::fwrite(body.constData(), 1, size_t(body.size()), stdout);
  return reply->error() == QNetworkReply::NoError ? 0 : 1;
}
