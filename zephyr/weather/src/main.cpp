// MIT License - see LICENSE
/*!
    \page zephyr-weather.html
    \title Zephyr: Weather Station
    \brief A touch-screen forecast on an i.MX RT1170 EVK, and in a window on Linux.

    A weather station for the MIMXRT1170-EVKB and its RK055HDMIPI4MA0 touch panel. The interface is QML, compiled to
    C++ for Nt Quick Ultralite; the forecast comes from \l{https://open-meteo.com}{Open-Meteo} with Nt Network, in a
    thread of its own. The same program runs in a window on Linux.

    \image Zephyr_IMX_RT1170.jpeg The weather station on an NXP i.MX RT1170 developer kit: the board, with its Ethernet cable, and the touch display beside it showing the forecast for Brisbane

    \section1 The screens

    The top of the screen is the weather now. Below it are the hours of the week, each temperature on a column as high
    as it is warm: drag them sideways to look ahead, and a flick carries on. Once the hours in the middle of the screen
    are past today, a badge says how many days ahead they are. At the bottom are the seven days, each with where its
    temperatures lie among those of the week.

    Touch the name of the place to choose another: type two letters or more, and touch a result. The board keeps the
    choice in flash. The forecast is fetched again every 15 minutes, or when the time at the top right is touched.
    Without a network the last forecast stays, and the program tries again every 10 seconds.

    Below, from the left: the forecast for Brisbane, the hours dragged to the day after tomorrow, and a forecast at
    night; then choosing a place, and the same program in a window on Linux.

    \table
    \row
        \li \inlineimage brisbane.png {The forecast for Brisbane, as the panel shows it}
        \li \inlineimage week.png {The hours dragged to the day after tomorrow, with the badge that says +2 days}
        \li \inlineimage night.png {The forecast for Tromsø at night, in the dark colors}
    \row
        \li \inlineimage search.png {Choosing a place with the keyboard of the panel}
        \li \inlineimage linux.png {The forecast in a window on Linux}
        \li
    \endtable

    \section1 Building and running

    A Zephyr application, built with west against a checkout of Nt; see \l{Zephyr examples}. On the board, with a
    network cable with DHCP in the 100 Mbit/s Ethernet port:

    \badcode
    west build -b mimxrt1170_evk@B/mimxrt1176/cm7 --shield rk055hdmipi4ma0 zephyr/weather -- \
        -DNT_ROOT=$PWD/../Nt6 -DNT_QMLTOCPP=$PWD/../Nt6/build/ntqmltocpp
    west flash -r linkserver
    \endcode

    On Linux, \c weather runs it in a window, where the mouse is the finger, and \c weather_pictures draws the screens
    from saved forecasts and checks them, with no display or network:

    \badcode
    cmake -S zephyr/weather/linux -B build-weather -DNT_ROOT=$PWD/../Nt6
    cmake --build build-weather
    build-weather/weather
    \endcode

    \section1 Classes used

    QCoreApplication, QDate, QJsonArray, QJsonDocument, QJsonObject, QNetworkAccessManager, QNetworkReply,
    QNetworkRequest, QSettings, QThread, QTimer, QUrl.

    Source: \l{https://github.com/open-nt/nt6-examples/tree/main/zephyr/weather}{zephyr/weather}
*/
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
