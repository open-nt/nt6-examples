// MIT License - see LICENSE
//
// Draws the screens of the weather station to PPM files in the directory that the command line names, and checks what
// touches do. The answers in data/ are real ones of the weather service, saved on 21 December 2026.
#include "WeatherScreen.h"
#include "client.h"
#include "forecast.h"

#include <QtCore/QFile>
#include <platform/headless.h>
#include <qul/application.h>
#include <qul/qul.h>

#include <cstdio>
#include <string>

namespace Headless = Qul::Platform::Headless;

// The network thread's side, which records what was asked.
static Place s_asked;
static std::string s_query;
static Place s_saved;
void startClient(ClientThread) {}
void requestForecast(const Place &place) { s_asked = place; }
void requestPlaces(const std::string &query) { s_query = query; }
Place loadPlace() { return defaultPlace(); }
void savePlace(const Place &place) { s_saved = place; }

static int s_failures = 0;
#define CHECK(cond)                                                                                                    \
    do {                                                                                                               \
        if (!(cond)) {                                                                                                 \
            std::printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond);                                                \
            ++s_failures;                                                                                              \
        }                                                                                                              \
    } while (0)

static QByteArray data(const char *name) {
    QFile file(QStringLiteral(DATA_DIR "/") + QString::fromUtf8(name) + QStringLiteral(".json"));
    CHECK(file.open(QIODevice::ReadOnly));
    return file.readAll();
}

static void tap(int x, int y) {
    Headless::touch(x, y, true);
    Headless::advance(20);
    Headless::touch(x, y, false);
    Headless::advance(20);
}

static void answerForecast(const char *name) {
    auto *answer = new Answer;
    answer->kind = Answer::Forecast;
    answer->place = s_asked;
    CHECK(readForecast(data(name), answer->report));
    deliver(answer);
    Headless::advance(20);
}

static void answerPlaces(const char *name) {
    auto *answer = new Answer;
    answer->kind = Answer::Places;
    answer->query = s_query;
    CHECK(readPlaces(data(name), answer->places));
    deliver(answer);
    Headless::advance(20);
}

static std::string s_directory = ".";
static void picture(const char *name) {
    Headless::advance(50);
    CHECK(Headless::writePpm((s_directory + "/" + name + ".ppm").c_str()));
}

// Where the keyboard has a letter.
static void typeKey(char c) {
    const std::string rows[] = {"qwertyuiop", "asdfghjkl", "zxcvbnm"};
    const int left[] = {5, 40, 76};
    if (c == ' ')
        return tap(350, 868 + 350);
    for (int r = 0; r < 3; ++r) {
        const size_t at = rows[r].find(c);
        if (at != std::string::npos)
            return tap(left[r] + int(at) * 71 + 35, 868 + 12 + r * 98 + 49);
    }
}

int main(int argc, char **argv) {
    if (argc > 1)
        s_directory = argv[1];
    Headless::setScreen(720, 1280, Qul::PixelFormat_RGB16); // The format of the panel.
    Qul::initHardware();
    Qul::initPlatform();
    static Qul::Application app;
    static WeatherScreen screen;
    Weather &weather = Weather::instance();
    weather.start(loadPlace());
    app.setRootItem(&screen);
    picture("1-starting");
    CHECK(s_asked.name == "Brisbane");
    CHECK(!weather.ready.value() && weather.busy.value());

    answerForecast("brisbane");
    picture("2-brisbane");
    CHECK(weather.ready.value() && !weather.busy.value());

    // The network goes: the forecast stays and the header says so.
    auto *failure = new Answer;
    failure->place = s_asked;
    deliver(failure);
    Headless::advance(20);
    CHECK(weather.offline.value() && weather.ready.value());
    tap(620, 60); // Asks again.
    CHECK(weather.busy.value());
    answerForecast("brisbane");
    CHECK(!weather.offline.value());

    // Another place, by name.
    tap(120, 60);
    CHECK(weather.choosing.value());
    picture("3-location");
    for (const char c : std::string("toowo"))
        typeKey(c);
    CHECK(weather.query.value() == "Toowo");
    CHECK(s_query == "Toowo");
    answerPlaces("places-toowo");
    picture("4-search");
    tap(650, 868 + 257); // Erase.
    CHECK(weather.query.value() == "Toow");

    // An answer to what was asked before is dropped.
    auto *late = new Answer;
    late->kind = Answer::Places;
    late->query = "Toowo";
    deliver(late);
    Headless::advance(20);
    CHECK(weather.hint.value() == "Searching");

    answerPlaces("places-toowo");
    tap(300, 264 + 48);
    CHECK(!weather.choosing.value());
    CHECK(weather.place.value() == "Toowoomba");
    CHECK(s_saved.name == "Toowoomba" && s_asked.name == "Toowoomba");
    CHECK(!weather.ready.value());

    // A forecast of the place that was left does not show.
    auto *left = new Answer;
    left->kind = Answer::Forecast;
    left->place = defaultPlace();
    deliver(left);
    Headless::advance(20);
    CHECK(!weather.ready.value());

    // No such place, and a name with an accent and a space.
    tap(120, 60);
    typeKey('x');
    typeKey('q');
    answerPlaces("places-none");
    CHECK(weather.hint.value() == "No place has that name");
    tap(650, 868 + 257);
    tap(650, 868 + 257);
    for (const char c : std::string("sao p"))
        typeKey(c);
    CHECK(s_query == "Sao P");
    answerPlaces("places-sao");
    tap(300, 264 + 48);
    CHECK(weather.place.value() == "S\u00e3o Paulo");
    answerForecast("sao-paulo");
    picture("5-sao-paulo");

    // Other skies.
    const struct {
        const char *file;
        const char *name;
        const char *picture;
    } others[] = {{"perth", "Perth", "6-perth"},
                  {"new-york", "New York", "7-new-york"},
                  {"singapore", "Singapore", "8-singapore"},
                  {"tromso", "Troms\u00f8", "9-tromso"}};
    double latitude = 1;
    for (const auto &o : others) {
        Place place;
        place.name = o.name;
        place.latitude = latitude++;
        weather.start(place);
        answerForecast(o.file);
        picture(o.picture);
    }
    tap(120, 60);
    picture("10-location-night");

    // What is no forecast is refused.
    Report report;
    CHECK(!readForecast("{\"error\":true}", report));
    CHECK(!readForecast("", report));
    PlaceList places;
    CHECK(!readPlaces("<html>", places));

    std::printf(s_failures == 0 ? "PASS\n" : "FAILED\n");
    return s_failures == 0 ? 0 : 1;
}
