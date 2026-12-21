// MIT License - see LICENSE
#pragma once

// Reads the answers of Open-Meteo (https://open-meteo.com), whose forecasts need no key.

#include "report.h"

#include <QtCore/QByteArray>
#include <QtCore/QString>

// The paths to ask for, below http://api.open-meteo.com and http://geocoding-api.open-meteo.com.
QString forecastUrl(const Place &place);
QString placesUrl(const QString &query);

// Return false if the answer is not what they expect.
bool readForecast(const QByteArray &json, Report &report);
bool readPlaces(const QByteArray &json, PlaceList &places);
