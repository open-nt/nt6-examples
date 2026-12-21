// MIT License - see LICENSE
#include "client.h"

#include "forecast.h"

#include <QtCore/QObject>
#include <QtCore/QSettings>
#include <QtCore/QThread>
#include <QtCore/QTimer>
#include <QtCore/QUrl>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>

#include <cstdio>
#include <memory>

namespace {

constexpr int refreshInterval = 15 * 60 * 1000; // Open-Meteo has new values every quarter of an hour.
constexpr int retryInterval = 10 * 1000;        // After a failure, such as before DHCP has an address.
constexpr int typingPause = 400;
constexpr int transferTimeout = 15 * 1000;

// Lives in the network thread.
class Client : public QObject {
public:
    Client() : m_network(this), m_refresh(this), m_typing(this) {
        m_refresh.setSingleShot(true);
        m_typing.setSingleShot(true);
        QObject::connect(&m_refresh, &QTimer::timeout, this, [this] { fetchForecast(); });
        QObject::connect(&m_typing, &QTimer::timeout, this, [this] { fetchPlaces(); });
    }

    void setPlace(const Place &place) {
        m_place = place;
        fetchForecast();
    }

    void setQuery(const std::string &query) {
        m_query = query;
        if (query.empty())
            m_typing.stop();
        else
            m_typing.start(typingPause);
    }

private:
    template <typename Done> void get(const QString &url, Done done) {
        QNetworkRequest request{QUrl(url)};
        request.setTransferTimeout(transferTimeout);
        QNetworkReply *reply = m_network.get(request);
        QObject::connect(reply, &QNetworkReply::finished, this, [reply, done] {
            const bool ok = reply->error() == QNetworkReply::NoError;
            if (!ok)
                std::printf("weather: %s\n", reply->errorString().toStdString().c_str());
            done(ok, reply->readAll());
            reply->deleteLater();
        });
    }

    void fetchForecast() {
        m_refresh.stop();
        const Place place = m_place;
        const int request = ++m_request;
        get(forecastUrl(place), [this, place, request](bool ok, const QByteArray &body) {
            if (request != m_request)
                return; // Another place was chosen meanwhile.
            auto answer = std::make_unique<Answer>();
            answer->place = place;
            if (ok && readForecast(body, answer->report))
                answer->kind = Answer::Forecast;
            const bool good = answer->kind == Answer::Forecast;
            if (good)
                std::printf("weather: %s %d C, %s, at %s\n", place.name.c_str(), answer->report.temperature,
                            answer->report.condition.c_str(), answer->report.updated.c_str());
            m_refresh.start(good ? refreshInterval : retryInterval);
            deliver(answer.release());
        });
    }

    void fetchPlaces() {
        const std::string query = m_query;
        get(placesUrl(QString::fromStdString(query)), [query](bool ok, const QByteArray &body) {
            auto answer = std::make_unique<Answer>();
            answer->query = query;
            if (ok && readPlaces(body, answer->places))
                answer->kind = Answer::Places;
            deliver(answer.release());
        });
    }

    QNetworkAccessManager m_network;
    QTimer m_refresh;
    QTimer m_typing;
    Place m_place;
    std::string m_query;
    int m_request = 0;
};

Client *s_client = nullptr;

template <typename Call> void inClient(Call call) {
    if (s_client)
        QMetaObject::invokeMethod(s_client, call, Qt::QueuedConnection);
}

} // namespace

void startClient(ClientThread where) {
    // Neither ends before the program does.
    s_client = new Client;
    if (where == ClientThread::Caller)
        return;
    static QThread thread;
    s_client->moveToThread(&thread);
    thread.setStackSize(32 * 1024);
    thread.start();
}

void requestForecast(const Place &place) {
    inClient([place] { s_client->setPlace(place); });
}

void requestPlaces(const std::string &query) {
    inClient([query] { s_client->setQuery(query); });
}

Place loadPlace() {
    const QSettings settings;
    Place place;
    place.name = settings.value("place/name").toString().toStdString();
    if (place.name.empty())
        return defaultPlace();
    place.region = settings.value("place/region").toString().toStdString();
    place.latitude = settings.value("place/latitude").toDouble();
    place.longitude = settings.value("place/longitude").toDouble();
    return place;
}

void savePlace(const Place &place) {
    // Writing to flash takes a while, so the network thread does it.
    inClient([place] {
        QSettings settings;
        settings.setValue("place/name", QString::fromStdString(place.name));
        settings.setValue("place/region", QString::fromStdString(place.region));
        settings.setValue("place/latitude", place.latitude);
        settings.setValue("place/longitude", place.longitude);
        settings.sync();
        if (settings.status() != QSettings::NoError)
            std::printf("weather: the location was not saved\n");
    });
}
