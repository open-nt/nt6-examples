// MIT License - see LICENSE
/*!
    \page location-vehicle-map.html
    \title Vehicle Map
    \brief A vehicle followed on a map in QML, from a recorded GNSS drive.

    PositionSource replays a recorded NMEA 0183 drive through Brisbane, and a MapView of OpenStreetMap tiles follows
    the vehicle: a MapQuickItem turned to its heading, its trail as a MapPolyline, a checkpoint as a MapCircle and a
    no-go area as a MapRectangle. SatelliteSource reads the satellites in view and in use from the same recording, and
    a panel shows the position, the speed and heading, and the distance and bearing from base with the coordinate
    value type. Drag the map to pan it and use the wheel to zoom; Follow puts the vehicle back in the middle.

    \badcode
    vehicle_map                                         shows the window
    vehicle_map -platform offscreen --grab out.png      writes a picture of it after five seconds, without tiles
    \endcode

    To read a receiver instead of the recording, set \c nmeaSource to \c{socket://host:port}, or name the source
    \c nmea with the parameter \c{nmea.source} set to \c{serial:/dev/ttyACM0}.

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target vehicle_map
    build/location/vehicle_map
    \endcode

    \section1 Classes used

    QGuiApplication, QQmlContext, QQuickView, QTimer, QUrl.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/location/vehicle_map.cpp}{location/vehicle_map.cpp}
    and \l{https://github.com/open-nt/nt6-examples/blob/main/location/vehicle_map.qml}{location/vehicle_map.qml}
*/
#include <QtCore/QTimer>
#include <QtCore/QUrl>
#include <QtGui/QGuiApplication>
#include <QtGui/QImage>
#include <QtQml/QQmlContext>
#include <QtQml/QQmlEngine>
#include <QtQuick/QQuickView>

#include <cstdio>

int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    const QStringList args = QCoreApplication::arguments();
    const qsizetype grab = args.indexOf(QStringLiteral("--grab"));
    if (grab >= 0 && grab + 1 >= args.size()) {
        std::fprintf(stderr, "--grab needs the name of a picture\n");
        return 2;
    }

    QQuickView view;
    view.setTitle(QStringLiteral("Vehicle Map"));
    view.setResizeMode(QQuickView::SizeRootObjectToView);
    // A picture for the tests is drawn without tiles: the OpenStreetMap servers are not for automated use.
    view.engine()->rootContext()->setContextProperty(QStringLiteral("tilesFromNetwork"), grab < 0);
    view.setSource(QUrl(QStringLiteral("qrc:/vehicle_map.qml")));
    if (view.status() != QQuickView::Ready)
        return 1; // the errors have been printed
    view.show();
    if (grab >= 0) {
        QTimer::singleShot(5000, &view,
                           [&] { QCoreApplication::exit(view.grabWindow().save(args.at(grab + 1)) ? 0 : 1); });
    }
    return app.exec();
}
