// MIT License - see LICENSE
#include "weather.h"

#include "client.h"

#include <qul/eventqueue.h>

#include <cmath>

namespace {

// The places offered before anything is typed. The first is where a new board starts.
const PlaceList &suggestions() {
    static const PlaceList list = {
        {"Brisbane", "Queensland, Australia", -27.4679, 153.0281},
        {"Sydney", "New South Wales, Australia", -33.8678, 151.2073},
        {"Melbourne", "Victoria, Australia", -37.8140, 144.9633},
        {"Perth", "Western Australia", -31.9522, 115.8614},
        {"Adelaide", "South Australia", -34.9287, 138.5986},
        {"Hobart", "Tasmania, Australia", -42.8794, 147.3294},
    };
    return list;
}

struct State {
    Place place;
    Report report;
    PlaceList places;
    HourModel *hours = nullptr;
    DayModel *days = nullptr;
    PlaceModel *placeModel = nullptr;
};

State &state() {
    static State s;
    return s;
}

bool same(const Place &a, const Place &b) {
    return std::fabs(a.latitude - b.latitude) < 0.01 && std::fabs(a.longitude - b.longitude) < 0.01;
}

void setPlaces(const PlaceList &places) {
    state().places = places;
    if (state().placeModel)
        state().placeModel->modelReset();
}

void showPlaces(const PlaceList &found) {
    Weather::instance().hint.setValue(found.empty() ? "No place has that name" : "Results");
    setPlaces(found);
}

// Brings the answers of the network thread to the thread of the engine. Events are copied with interrupts off, so they
// are pointers, which the queue owns.
struct Answers : Qul::EventQueue<Answer *, Qul::EventQueueOverrunPolicy_OverwriteOldest, 8> {
    void onEvent(Answer *const &answer) override {
        Weather &weather = Weather::instance();
        switch (answer->kind) {
        case Answer::Forecast:
            // An answer for a place that was left meanwhile is late.
            if (same(answer->place, state().place))
                weather.show(answer->report);
            break;
        case Answer::Places:
            if (weather.choosing.value() && answer->query == weather.query.value())
                showPlaces(answer->places);
            break;
        case Answer::Failed:
            if (!answer->query.empty())
                weather.hint.setValue("No network");
            else if (same(answer->place, state().place))
                weather.failed();
            break;
        }
        delete answer;
    }
    void onEventDiscarded(Answer *const &answer) override { delete answer; }
};

Answers &answers() {
    static Answers queue;
    return queue;
}

} // namespace

Place defaultPlace() { return suggestions().front(); }

void deliver(Answer *answer) { answers().postEvent(answer); }

void Weather::start(const Place &where) {
    answers();
    state().place = where;
    place.setValue(where.name);
    day.setValue(true);
    refresh();
}

void Weather::refresh() {
    busy.setValue(true);
    requestForecast(state().place);
}

void Weather::show(const Report &r) {
    state().report = r;
    date.setValue(r.date);
    updated.setValue(r.updated);
    condition.setValue(r.condition);
    icon.setValue(r.icon);
    sky.setValue(r.sky);
    day.setValue(r.day);
    temperature.setValue(r.temperature);
    feelsLike.setValue(r.feelsLike);
    high.setValue(r.high);
    low.setValue(r.low);
    humidity.setValue(r.humidity);
    wind.setValue(r.wind);
    windFrom.setValue(r.windFrom);
    rain.setValue(r.rain);
    uv.setValue(r.uv);
    firstHour.setValue(r.firstHour);
    if (state().hours)
        state().hours->modelReset();
    if (state().days)
        state().days->modelReset();
    ready.setValue(true);
    busy.setValue(false);
    offline.setValue(false);
}

void Weather::failed() {
    busy.setValue(false);
    offline.setValue(true);
}

void Weather::openPlaces() {
    query.setValue("");
    search();
    choosing.setValue(true);
}

void Weather::closePlaces() { choosing.setValue(false); }

void Weather::type(const std::string &text) {
    if (query.value().size() >= 24 || (text == " " && query.value().empty()))
        return;
    // A capital at the start of each word, as place names have.
    std::string next = text;
    const std::string &q = query.value();
    if ((q.empty() || q.back() == ' ') && next.size() == 1 && next[0] >= 'a' && next[0] <= 'z')
        next[0] = char(next[0] - 'a' + 'A');
    query.setValue(q + next);
    search();
}

void Weather::erase() {
    std::string q = query.value();
    if (q.empty())
        return;
    q.pop_back();
    query.setValue(q);
    search();
}

void Weather::search() {
    // The service answers from two letters on.
    if (query.value().size() < 2) {
        hint.setValue(query.value().empty() ? "Suggestions" : "Keep typing");
        if (query.value().empty())
            setPlaces(suggestions());
        requestPlaces("");
        return;
    }
    hint.setValue("Searching");
    requestPlaces(query.value());
}

void Weather::choose(int index) {
    if (index < 0 || index >= int(state().places.size()))
        return;
    const Place chosen = state().places[size_t(index)];
    choosing.setValue(false);
    if (same(chosen, state().place))
        return;
    savePlace(chosen);
    // The old forecast is not this place's.
    ready.setValue(false);
    offline.setValue(false);
    start(chosen);
}

HourModel::HourModel() { state().hours = this; }
int HourModel::count() const { return int(state().report.hours.size()); }
Hour HourModel::data(int index) const { return state().report.hours[size_t(index)]; }

DayModel::DayModel() { state().days = this; }
int DayModel::count() const { return int(state().report.days.size()); }
Day DayModel::data(int index) const { return state().report.days[size_t(index)]; }

PlaceModel::PlaceModel() { state().placeModel = this; }
int PlaceModel::count() const { return int(state().places.size()); }
PlaceRow PlaceModel::data(int index) const {
    const Place &p = state().places[size_t(index)];
    return {p.name, p.region, same(p, state().place)};
}
