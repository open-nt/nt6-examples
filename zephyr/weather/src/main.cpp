// MIT License - see LICENSE
//
// A weather station for the MIMXRT1170-EVKB and its RK055HDMIPI4MA0 touch panel. The interface is QML, compiled to C++
// for Nt Quick Ultralite; the forecast comes from Open-Meteo with Nt Network, in a thread of its own.
#include "WeatherScreen.h"
#include "client.h"

#include <QtCore/QCoreApplication>
#include <qul/application.h>
#include <qul/qul.h>

int main(int argc, char **argv) {
    // Nt Core wants its application object, though the main thread runs the engine's loop and not Nt's.
    QCoreApplication core(argc, argv);
    QCoreApplication::setOrganizationName("Nt");
    QCoreApplication::setApplicationName("weather");

    Qul::initHardware();
    Qul::initPlatform();
    static Qul::Application app;
    static WeatherScreen screen;
    startClient(ClientThread::Own);
    Weather::instance().start(loadPlace());
    app.setRootItem(&screen);
    app.exec();
    return 0;
}
