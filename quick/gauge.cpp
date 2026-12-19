// MIT License - see LICENSE
/*!
    \page gauge.html
    \title Gauge
    \brief A vehicle speed gauge and compass rose in QML, drawn with Qt Quick Shapes and Canvas.

    A crew station's speed gauge and heading indicator written in QML. The scale, its ticks and numerals are drawn
    once by a \c Canvas with its 2D context; the coloured bands, the needle and the compass rose are \c Shape items
    whose \c ShapePath elements are arcs, lines and SVG path data, filled with gradients. An animation sweeps the
    speed and turns the heading, and only the needle and the rose move: the canvas is not painted again.

    \badcode
    gauge                    shows the gauge until the window is closed
    gauge --grab gauge.png   shows it for two seconds, saves a picture of the window and quits
    \endcode

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target gauge
    build/gauge
    \endcode

    \section1 Classes used

    QGuiApplication, QImage, QQmlComponent, QQuickItem, QQuickView, QTimer.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/quick/gauge.cpp}{quick/gauge.cpp}
*/
#include <QGuiApplication>
#include <QImage>
#include <QQmlComponent>
#include <QQuickItem>
#include <QQuickView>
#include <QTimer>

#include <cstdio>

static const char *const kDocument = R"QML(
import QtQuick
import QtQuick.Shapes

Rectangle {
    id: root
    width: 640; height: 360
    color: "#14181d"

    property real speed: 0          // km/h, 0 to 120
    property real heading: 0        // degrees, 0 is north
    readonly property real maxSpeed: 120
    // The scale runs clockwise from 135 degrees (bottom left) through 270 degrees of arc.
    readonly property real startAngle: 135
    readonly property real sweep: 270

    // The speed sweeps up and down every eight seconds and the heading turns once every twelve.
    property real time: 0
    Timer {
        interval: 16; running: true; repeat: true
        onTriggered: {
            root.time += interval / 1000
            root.speed = 59 - 59 * Math.cos(root.time * Math.PI / 4)
            root.heading = (root.time * 30) % 360
        }
    }

    // The speed gauge.
    Item {
        id: gauge
        x: 20; y: 20; width: 320; height: 320
        readonly property real cx: width / 2
        readonly property real cy: height / 2
        readonly property real radius: width / 2 - 12

        // The face: a dark disc with a soft edge.
        Shape {
            anchors.fill: parent
            antialiasing: true
            ShapePath {
                strokeColor: "#3a424c"; strokeWidth: 3
                fillGradient: RadialGradient {
                    centerX: gauge.cx; centerY: gauge.cy; centerRadius: gauge.radius
                    focalX: gauge.cx; focalY: gauge.cy * 0.8
                    GradientStop { position: 0; color: "#2a313a" }
                    GradientStop { position: 1; color: "#101317" }
                }
                PathAngleArc {
                    centerX: gauge.cx; centerY: gauge.cy
                    radiusX: gauge.radius; radiusY: gauge.radius
                    startAngle: 0; sweepAngle: 360
                }
            }
        }

        // The green, amber and red bands of the scale.
        Shape {
            anchors.fill: parent
            antialiasing: true
            ShapePath {
                fillColor: "transparent"; strokeColor: "#2e9e5b"; strokeWidth: 10; capStyle: ShapePath.FlatCap
                PathAngleArc {
                    centerX: gauge.cx; centerY: gauge.cy; radiusX: gauge.radius - 18; radiusY: gauge.radius - 18
                    startAngle: root.startAngle; sweepAngle: root.sweep * 80 / root.maxSpeed
                }
            }
            ShapePath {
                fillColor: "transparent"; strokeColor: "#d9a521"; strokeWidth: 10; capStyle: ShapePath.FlatCap
                PathAngleArc {
                    centerX: gauge.cx; centerY: gauge.cy; radiusX: gauge.radius - 18; radiusY: gauge.radius - 18
                    startAngle: root.startAngle + root.sweep * 80 / root.maxSpeed
                    sweepAngle: root.sweep * 20 / root.maxSpeed
                }
            }
            ShapePath {
                fillColor: "transparent"; strokeColor: "#d64541"; strokeWidth: 10; capStyle: ShapePath.FlatCap
                PathAngleArc {
                    centerX: gauge.cx; centerY: gauge.cy; radiusX: gauge.radius - 18; radiusY: gauge.radius - 18
                    startAngle: root.startAngle + root.sweep * 100 / root.maxSpeed
                    sweepAngle: root.sweep * 20 / root.maxSpeed
                }
            }
        }

        // The ticks and numerals, painted once.
        Canvas {
            anchors.fill: parent
            onPaint: {
                var ctx = getContext("2d")
                ctx.reset()
                ctx.translate(gauge.cx, gauge.cy)
                ctx.strokeStyle = "#d0d6dd"
                ctx.fillStyle = "#d0d6dd"
                ctx.font = "bold 18px sans-serif"
                ctx.textAlign = "center"
                ctx.textBaseline = "middle"
                for (var v = 0; v <= root.maxSpeed; v += 5) {
                    var a = (root.startAngle + root.sweep * v / root.maxSpeed) * Math.PI / 180
                    var major = v % 20 === 0
                    var outer = gauge.radius - 28
                    var inner = outer - (major ? 18 : 9)
                    ctx.lineWidth = major ? 3 : 1.5
                    ctx.beginPath()
                    ctx.moveTo(Math.cos(a) * inner, Math.sin(a) * inner)
                    ctx.lineTo(Math.cos(a) * outer, Math.sin(a) * outer)
                    ctx.stroke()
                    if (major)
                        ctx.fillText(v.toString(), Math.cos(a) * (inner - 20), Math.sin(a) * (inner - 20))
                }
                ctx.font = "14px sans-serif"
                ctx.fillStyle = "#8a96a3"
                ctx.fillText("km/h", 0, 60)
            }
        }

        // The needle, turned about the centre.
        Shape {
            anchors.fill: parent
            antialiasing: true
            rotation: root.startAngle + root.sweep * root.speed / root.maxSpeed + 90
            ShapePath {
                strokeColor: "#ff6b3d"; strokeWidth: 1
                fillGradient: LinearGradient {
                    x1: gauge.cx - 6; y1: 0; x2: gauge.cx + 6; y2: 0
                    GradientStop { position: 0; color: "#ff8a5c" }
                    GradientStop { position: 1; color: "#c7381a" }
                }
                startX: gauge.cx - 6; startY: gauge.cy
                PathLine { x: gauge.cx; y: gauge.cy - gauge.radius + 36 }
                PathLine { x: gauge.cx + 6; y: gauge.cy }
                PathArc { x: gauge.cx - 6; y: gauge.cy; radiusX: 6; radiusY: 6 }
            }
        }

        // The hub and the reading.
        Shape {
            anchors.fill: parent
            antialiasing: true
            ShapePath {
                strokeColor: "#5b6570"; strokeWidth: 2; fillColor: "#20262d"
                PathAngleArc { centerX: gauge.cx; centerY: gauge.cy; radiusX: 14; radiusY: 14; sweepAngle: 360 }
            }
        }
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            y: gauge.cy + 80
            text: Math.round(root.speed)
            color: "#ffffff"; font.pixelSize: 34; font.bold: true
        }
    }

    // The compass rose: points drawn from SVG path data, turned to the heading.
    Item {
        id: compass
        x: 380; y: 60; width: 240; height: 240

        Shape {
            anchors.fill: parent
            antialiasing: true
            ShapePath {
                strokeColor: "#3a424c"; strokeWidth: 2
                fillGradient: ConicalGradient {
                    centerX: 120; centerY: 120; angle: 90
                    GradientStop { position: 0.0; color: "#1d232a" }
                    GradientStop { position: 0.5; color: "#2b333c" }
                    GradientStop { position: 1.0; color: "#1d232a" }
                }
                PathAngleArc { centerX: 120; centerY: 120; radiusX: 112; radiusY: 112; sweepAngle: 360 }
            }
        }

        Shape {
            anchors.fill: parent
            antialiasing: true
            rotation: -root.heading
            // The four cardinal points, light on one side and dark on the other.
            ShapePath {
                fillColor: "#c9d1d9"; strokeColor: "transparent"
                PathSvg { path: "M 120 20 L 132 120 L 120 120 Z M 220 120 L 120 132 L 120 120 Z M 120 220 L 108 120 L 120 120 Z M 20 120 L 120 108 L 120 120 Z" }
            }
            ShapePath {
                fillColor: "#6b7682"; strokeColor: "transparent"
                PathSvg { path: "M 120 20 L 108 120 L 120 120 Z M 220 120 L 120 108 L 120 120 Z M 120 220 L 132 120 L 120 120 Z M 20 120 L 120 132 L 120 120 Z" }
            }
            // North in red.
            ShapePath {
                fillColor: "#d64541"; strokeColor: "transparent"
                PathSvg { path: "M 120 20 L 132 120 L 108 120 Z" }
            }
            ShapePath {
                fillColor: "#e6e6e6"; strokeColor: "transparent"
                PathText { x: 112; y: 0; text: "N"; font.pixelSize: 18; font.bold: true }
            }
        }
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.bottom
            text: ("00" + Math.round(root.heading) % 360).slice(-3) + "°"
            color: "#ffffff"; font.pixelSize: 24; font.bold: true
        }
    }
}
)QML";

int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    QString grabFile;
    for (int i = 1; i < argc; ++i)
        if (QString::fromLocal8Bit(argv[i]) == QLatin1String("--grab") && i + 1 < argc)
            grabFile = QString::fromLocal8Bit(argv[++i]);

    QQuickView view;
    view.setTitle(QStringLiteral("Gauge"));
    view.setResizeMode(QQuickView::SizeRootObjectToView);
    QQmlComponent component(view.engine());
    component.setData(QByteArray(kDocument), QUrl(QStringLiteral("qrc:/gauge.qml")));
    auto *root = qobject_cast<QQuickItem *>(component.create());
    if (!root) {
        std::fprintf(stderr, "%s\n", qPrintable(component.errorString()));
        return 1;
    }
    root->setParentItem(view.contentItem());
    view.resize(640, 360);
    root->setSize(QSizeF(640, 360));
    view.show();

    if (!grabFile.isEmpty()) {
        QTimer::singleShot(2000, &app, [&] {
            const bool saved = view.grabWindow().save(grabFile);
            std::printf("%s %s\n", saved ? "saved" : "could not save", qPrintable(grabFile));
            app.exit(saved ? 0 : 1);
        });
    }
    return app.exec();
}
