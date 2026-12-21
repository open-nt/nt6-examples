// MIT License - see LICENSE
#pragma once

// A forecast and a place, in plain C++: what the network thread hands to the thread that draws.

#include <string>
#include <vector>

// The color of the sky behind the current weather.
enum Sky { ClearSky = 0, CloudySky = 1, RainySky = 2, StormySky = 3, NightSky = 4, PaleSky = 5 };

struct Hour {
    std::string label;
    std::string icon;
    int temperature = 0;
    int rain = 0;
    double level = 0; // 0 for the coldest hour shown, 1 for the warmest
    bool now = false;
    bool newDay = false; // the first hour of a day, whose label is the day's name
};

struct Day {
    std::string label;
    std::string icon;
    int rain = 0;
    int low = 0;
    int high = 0;
    double from = 0; // where low and high lie between the coldest and the warmest of the week, from 0 to 1
    double to = 0;
};

struct PlaceRow {
    std::string name;
    std::string region;
    bool current = false;
};

struct Place {
    std::string name;
    std::string region;
    double latitude = 0;
    double longitude = 0;
};
using PlaceList = std::vector<Place>;

struct Report {
    std::string date;
    std::string updated;
    std::string condition;
    std::string icon;
    int sky = ClearSky;
    bool day = true;
    int temperature = 0;
    int feelsLike = 0;
    int high = 0;
    int low = 0;
    int humidity = 0;
    int wind = 0;
    std::string windFrom;
    int rain = 0;
    int uv = 0;
    int firstHour = 0; // the hour of the day of the first of the hours, from 0 to 23
    std::vector<Hour> hours;
    std::vector<Day> days;
};

inline bool operator==(const Hour &a, const Hour &b) {
    return a.label == b.label && a.icon == b.icon && a.temperature == b.temperature && a.rain == b.rain &&
           a.level == b.level && a.now == b.now && a.newDay == b.newDay;
}
inline bool operator==(const Day &a, const Day &b) {
    return a.label == b.label && a.icon == b.icon && a.rain == b.rain && a.low == b.low && a.high == b.high &&
           a.from == b.from && a.to == b.to;
}
inline bool operator==(const PlaceRow &a, const PlaceRow &b) {
    return a.name == b.name && a.region == b.region && a.current == b.current;
}
