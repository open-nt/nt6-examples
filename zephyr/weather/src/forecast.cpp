// MIT License - see LICENSE
#include "forecast.h"

#include <QtCore/QDate>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QUrl>

#include <algorithm>
#include <cmath>

namespace {

constexpr int hoursShown = 7 * 24; // The week. Eight fit on the screen; the others are dragged to.
constexpr int placesShown = 6;

int rounded(const QJsonValue &v) { return int(std::lround(v.toDouble())); }

struct Condition {
    const char *text;
    const char *icon; // The day's icon; clear and partly have one for the night too.
    Sky sky;
};

// The weather codes of the World Meteorological Organization that Open-Meteo uses.
Condition condition(int code) {
    switch (code) {
    case 0:
        return {"Clear", "clear", ClearSky};
    case 1:
        return {"Mostly clear", "partly", ClearSky};
    case 2:
        return {"Partly cloudy", "partly", ClearSky};
    case 3:
        return {"Overcast", "cloudy", CloudySky};
    case 45:
    case 48:
        return {"Fog", "fog", PaleSky};
    case 51:
    case 53:
    case 55:
        return {"Drizzle", "drizzle", RainySky};
    case 56:
    case 57:
        return {"Freezing drizzle", "drizzle", RainySky};
    case 61:
        return {"Light rain", "drizzle", RainySky};
    case 63:
        return {"Rain", "rain", RainySky};
    case 65:
        return {"Heavy rain", "rain", RainySky};
    case 66:
    case 67:
        return {"Freezing rain", "rain", RainySky};
    case 71:
    case 73:
    case 75:
    case 77:
        return {"Snow", "snow", PaleSky};
    case 80:
    case 81:
        return {"Showers", "rain", RainySky};
    case 82:
        return {"Heavy showers", "rain", RainySky};
    case 85:
    case 86:
        return {"Snow showers", "snow", PaleSky};
    case 95:
        return {"Thunderstorm", "storm", StormySky};
    case 96:
    case 99:
        return {"Storm with hail", "storm", StormySky};
    default:
        return {"Cloudy", "cloudy", CloudySky};
    }
}

std::string iconName(const Condition &c, bool day) {
    std::string name = c.icon;
    if (name == "clear" || name == "partly")
        name += day ? "-day" : "-night";
    return name;
}

const char *compass(int degrees) {
    static const char *const names[] = {"N", "NE", "E", "SE", "S", "SW", "W", "NW"};
    return names[((degrees % 360 + 360 + 22) / 45) % 8];
}

const char *dayName(const QDate &date) {
    static const char *const names[] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    return date.isValid() ? names[date.dayOfWeek() - 1] : "";
}

std::string longDate(const QDate &date) {
    static const char *const months[] = {"January", "February", "March",     "April",   "May",      "June",
                                         "July",    "August",   "September", "October", "November", "December"};
    if (!date.isValid())
        return std::string();
    return std::string(dayName(date)) + " " + std::to_string(date.day()) + " " + months[date.month() - 1];
}

// The program bakes the letters of Latin-1. Others lose their accents, and what is not a Latin letter goes.
std::string printable(const QString &text) {
    QString out;
    for (const QChar c : text) {
        if (c.unicode() <= 0xff)
            out += c;
        else
            for (const QChar part : QString(c).normalized(QString::NormalizationForm_D))
                if (part.unicode() < 0x80)
                    out += part;
    }
    return out.trimmed().toStdString();
}

} // namespace

QString forecastUrl(const Place &place) {
    return QStringLiteral("http://api.open-meteo.com/v1/forecast?latitude=%1&longitude=%2"
                          "&current=temperature_2m,relative_humidity_2m,apparent_temperature,is_day,weather_code,"
                          "wind_speed_10m,wind_direction_10m"
                          "&hourly=temperature_2m,weather_code,precipitation_probability,is_day"
                          "&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_probability_max,"
                          "uv_index_max&timezone=auto&forecast_days=7&forecast_hours=%3")
        .arg(place.latitude, 0, 'f', 4)
        .arg(place.longitude, 0, 'f', 4)
        .arg(hoursShown);
}

QString placesUrl(const QString &query) {
    return QStringLiteral("http://geocoding-api.open-meteo.com/v1/search?count=%1&name=").arg(placesShown) +
           QString::fromLatin1(QUrl::toPercentEncoding(query));
}

bool readForecast(const QByteArray &json, Report &r) {
    const QJsonObject root = QJsonDocument::fromJson(json).object();
    const QJsonObject current = root.value("current").toObject();
    const QJsonObject hourly = root.value("hourly").toObject();
    const QJsonObject daily = root.value("daily").toObject();
    const QJsonArray hourTimes = hourly.value("time").toArray();
    const QJsonArray dayTimes = daily.value("time").toArray();
    if (current.isEmpty() || hourTimes.isEmpty() || dayTimes.isEmpty())
        return false;

    // Times are local to the place, as in "2026-12-21T18:15".
    const QString time = current.value("time").toString();
    const Condition now = condition(current.value("weather_code").toInt());
    r.day = current.value("is_day").toInt() != 0;
    r.date = longDate(QDate::fromString(time.left(10), Qt::ISODate));
    r.updated = time.mid(11, 5).toStdString();
    r.condition = now.text;
    r.icon = iconName(now, r.day);
    r.sky = r.day ? now.sky : NightSky;
    r.temperature = rounded(current.value("temperature_2m"));
    r.feelsLike = rounded(current.value("apparent_temperature"));
    r.humidity = rounded(current.value("relative_humidity_2m"));
    r.wind = rounded(current.value("wind_speed_10m"));
    r.windFrom = compass(rounded(current.value("wind_direction_10m")));

    const QJsonArray hourTemperatures = hourly.value("temperature_2m").toArray();
    const QJsonArray hourCodes = hourly.value("weather_code").toArray();
    const QJsonArray hourRain = hourly.value("precipitation_probability").toArray();
    const QJsonArray hourDay = hourly.value("is_day").toArray();
    r.hours.clear();
    r.firstHour = hourTimes.at(0).toString().mid(11, 2).toInt();
    for (int i = 0; i < std::min(hoursShown, int(hourTimes.size())); ++i) {
        Hour h;
        h.now = i == 0;
        const QString hourTime = hourTimes.at(i).toString();
        const QString hour = hourTime.mid(11, 2);
        h.newDay = !h.now && hour == QLatin1String("00");
        h.label = h.now      ? "Now"
                  : h.newDay ? std::string(dayName(QDate::fromString(hourTime.left(10), Qt::ISODate))).substr(0, 3)
                             : hour.toStdString();
        h.icon = iconName(condition(hourCodes.at(i).toInt()), hourDay.at(i).toInt() != 0);
        h.temperature = rounded(hourTemperatures.at(i));
        h.rain = rounded(hourRain.at(i));
        r.hours.push_back(h);
    }
    // The hour began a while ago: its first column shows what it is like now.
    r.hours.front().icon = r.icon;
    r.hours.front().temperature = r.temperature;
    const auto byTemperature = [](const Hour &a, const Hour &b) { return a.temperature < b.temperature; };
    const auto range = std::minmax_element(r.hours.begin(), r.hours.end(), byTemperature);
    const int coldest = range.first->temperature;
    // A steady evening stays flat: less than six degrees do not fill the height.
    const int span = std::max(6, range.second->temperature - coldest);
    for (Hour &h : r.hours)
        h.level = double(h.temperature - coldest) / span;

    const QJsonArray highs = daily.value("temperature_2m_max").toArray();
    const QJsonArray lows = daily.value("temperature_2m_min").toArray();
    const QJsonArray dayCodes = daily.value("weather_code").toArray();
    const QJsonArray dayRain = daily.value("precipitation_probability_max").toArray();
    r.days.clear();
    for (int i = 0; i < int(dayTimes.size()); ++i) {
        Day d;
        const QDate date = QDate::fromString(dayTimes.at(i).toString(), Qt::ISODate);
        d.label = i == 0 ? "Today" : std::string(dayName(date)).substr(0, 3);
        d.icon = iconName(condition(dayCodes.at(i).toInt()), true);
        d.rain = rounded(dayRain.at(i));
        d.low = rounded(lows.at(i));
        d.high = rounded(highs.at(i));
        r.days.push_back(d);
    }
    int low = r.days.front().low;
    int high = r.days.front().high;
    for (const Day &d : r.days) {
        low = std::min(low, d.low);
        high = std::max(high, d.high);
    }
    for (Day &d : r.days) {
        d.from = double(d.low - low) / std::max(1, high - low);
        d.to = double(d.high - low) / std::max(1, high - low);
    }
    r.high = r.days.front().high;
    r.low = r.days.front().low;
    r.rain = r.days.front().rain;
    r.uv = rounded(daily.value("uv_index_max").toArray().at(0));
    return true;
}

bool readPlaces(const QByteArray &json, PlaceList &places) {
    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(json, &error);
    if (error.error != QJsonParseError::NoError || !document.isObject())
        return false;
    places.clear();
    // A search that finds nothing answers without "results".
    for (const QJsonValue &v : document.object().value("results").toArray()) {
        const QJsonObject o = v.toObject();
        Place p;
        p.name = printable(o.value("name").toString());
        const std::string state = printable(o.value("admin1").toString());
        const std::string country = printable(o.value("country").toString());
        p.region = state.empty() || state == p.name ? country : state + ", " + country;
        p.latitude = o.value("latitude").toDouble();
        p.longitude = o.value("longitude").toDouble();
        if (!p.name.empty())
            places.push_back(p);
    }
    return true;
}
