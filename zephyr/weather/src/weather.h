// MIT License - see LICENSE
#pragma once

// What QML sees of the application. ntqmltocpp reads this header (INTERFACE_FILES): the properties and functions of the
// singleton Weather, and the models of the hours, the days and the places. All of it belongs to the thread that runs
// the engine.

#include "report.h"

#include <qul/model.h>
#include <qul/property.h>
#include <qul/singleton.h>

#include <string>

struct Weather : Qul::Singleton<Weather> {
    // The forecast.
    Qul::Property<bool> ready;   // a forecast has arrived
    Qul::Property<bool> busy;    // one is on its way
    Qul::Property<bool> offline; // the last attempt failed
    Qul::Property<std::string> place;
    Qul::Property<std::string> date;
    Qul::Property<std::string> updated;
    Qul::Property<std::string> condition;
    Qul::Property<std::string> icon;
    Qul::Property<int> sky; // a Sky of report.h, which picks the color of the header
    Qul::Property<bool> day;
    Qul::Property<int> temperature;
    Qul::Property<int> feelsLike;
    Qul::Property<int> high;
    Qul::Property<int> low;
    Qul::Property<int> humidity;
    Qul::Property<int> wind;
    Qul::Property<std::string> windFrom;
    Qul::Property<int> rain;
    Qul::Property<int> uv;
    Qul::Property<int> firstHour; // the hour of the day of the first of the hours

    // The page that sets the location.
    Qul::Property<bool> choosing;
    Qul::Property<std::string> query;
    Qul::Property<std::string> hint;

    void refresh();
    void openPlaces();
    void closePlaces();
    void type(const std::string &text);
    void erase();
    void choose(int index);

    // Called by the event queue of weather.cpp, and by the program that draws the mockups.
    void show(const Report &report);
    void failed();
    // Shows place and asks for its forecast.
    void start(const Place &place);

private:
    void search();
};

struct HourModel : Qul::ListModel<Hour> {
    HourModel();
    int count() const override;
    Hour data(int index) const override;
};

struct DayModel : Qul::ListModel<Day> {
    DayModel();
    int count() const override;
    Day data(int index) const override;
};

struct PlaceModel : Qul::ListModel<PlaceRow> {
    PlaceModel();
    int count() const override;
    PlaceRow data(int index) const override;
};
