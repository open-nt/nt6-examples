// MIT License - see LICENSE
#pragma once

// The network side, a QNetworkAccessManager in a thread with Nt Core's event loop. The functions here are called from
// the thread of the engine and return at once; answers come back through deliver().

#include "report.h"

struct Answer {
    enum Kind { Forecast, Places, Failed };
    Kind kind = Failed;
    Place place;       // of a forecast, and of a forecast that failed
    std::string query; // of a search, and of a search that failed
    Report report;
    PlaceList places;
};

// Where the client runs: in a thread of its own on the board, whose main thread runs the engine's loop, or in the
// calling thread when that runs Nt's event loop, as on the desktop.
enum class ClientThread { Own, Caller };
void startClient(ClientThread where);
// Asks for the forecast of place now, and again every quarter of an hour.
void requestForecast(const Place &place);
// Looks places up by name, a moment after the last call. An empty query cancels the search.
void requestPlaces(const std::string &query);

// The place kept by savePlace(), or defaultPlace().
Place loadPlace();
void savePlace(const Place &place);

// Implemented in weather.cpp. deliver() takes the answer over and may be called from any thread.
Place defaultPlace();
void deliver(Answer *answer);
