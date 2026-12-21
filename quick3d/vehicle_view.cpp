// MIT License - see LICENSE
/*!
    \page vehicle-view.html
    \title Vehicle View
    \brief A 3D view of a vehicle in QML with Nt Quick 3D: a model built from the built-in meshes, lights, a camera
    that the finger turns, and picking.

    A crew display's view of its own vehicle, declared with \c{import QtQuick3D}: a hull, a turret, a barrel and
    eight wheels made of the built-in meshes, on a ground plane, lit by a directional light and a point light,
    seen through a perspective camera on a node that turns slowly round the vehicle. Dragging across the view
    turns it by hand. A tap picks the part under the finger with \c View3D.pick(), lights it up and names it in
    the corner.

    \badcode
    vehicle_view                    shows the view until the window is closed
    vehicle_view --grab view.png    shows it for three seconds, saves a picture of the window and quits
    \endcode

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target vehicle_view
    build/vehicle_view
    \endcode

    \section1 Classes used

    QGuiApplication, QImage, QQmlComponent, QQuickItem, QQuickView, QTimer.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/quick3d/vehicle_view.cpp}{quick3d/vehicle_view.cpp}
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
import QtQuick3D

Rectangle {
    id: root
    width: 800; height: 480
    color: "#101820"

    property real heading: 30
    property string selected: ""
    readonly property color highlight: "#f5a524"

    View3D {
        id: view
        anchors.fill: parent

        environment: SceneEnvironment {
            backgroundMode: SceneEnvironment.Color
            clearColor: "#101820"
            antialiasingMode: SceneEnvironment.SSAA
            antialiasingQuality: SceneEnvironment.Medium
        }

        // The camera rides on a node at the vehicle's centre; turning the node circles the camera round it.
        Node {
            eulerRotation.y: root.heading
            PerspectiveCamera {
                position: Qt.vector3d(0, 260, 620)
                eulerRotation.x: -20
            }
        }

        DirectionalLight {
            eulerRotation.x: -45
            eulerRotation.y: 30
            brightness: 1.1
            ambientColor: "#303840"
        }
        PointLight {
            position: Qt.vector3d(-300, 200, 300)
            color: "#ffd9a0"
            brightness: 0.6
            quadraticFade: 0
        }

        Model {
            source: "#Rectangle"
            eulerRotation.x: -90
            scale: Qt.vector3d(12, 12, 1)
            materials: PrincipledMaterial { baseColor: "#3a4a3a"; roughness: 0.9 }
        }

        Node {
            y: 70
            Model {
                objectName: "Hull"
                source: "#Cube"
                scale: Qt.vector3d(4.2, 0.9, 2.2)
                pickable: true
                materials: PrincipledMaterial {
                    baseColor: root.selected === "Hull" ? root.highlight : "#6b7a4f"
                    roughness: 0.6; metalness: 0.2
                }
            }
            Model {
                objectName: "Turret"
                source: "#Cube"
                position: Qt.vector3d(-30, 75, 0)
                scale: Qt.vector3d(1.8, 0.6, 1.5)
                pickable: true
                materials: PrincipledMaterial {
                    baseColor: root.selected === "Turret" ? root.highlight : "#5d6b44"
                    roughness: 0.6; metalness: 0.2
                }
            }
            Model {
                objectName: "Barrel"
                source: "#Cylinder"
                position: Qt.vector3d(90, 80, 0)
                eulerRotation.z: 90
                scale: Qt.vector3d(0.12, 2.0, 0.12)
                pickable: true
                materials: PrincipledMaterial {
                    baseColor: root.selected === "Barrel" ? root.highlight : "#3c4430"
                    roughness: 0.5; metalness: 0.4
                }
            }
            Node {
                id: wheels
                // One material for all eight wheels.
                PrincipledMaterial {
                    id: rubber
                    baseColor: root.selected === "Wheel" ? root.highlight : "#222222"
                    roughness: 0.8
                }
                Model { objectName: "Wheel"; source: "#Cylinder"; pickable: true; materials: rubber
                        position: Qt.vector3d(-150, -30, 115); eulerRotation.x: 90; scale: Qt.vector3d(0.7, 0.3, 0.7) }
                Model { objectName: "Wheel"; source: "#Cylinder"; pickable: true; materials: rubber
                        position: Qt.vector3d(-50, -30, 115); eulerRotation.x: 90; scale: Qt.vector3d(0.7, 0.3, 0.7) }
                Model { objectName: "Wheel"; source: "#Cylinder"; pickable: true; materials: rubber
                        position: Qt.vector3d(50, -30, 115); eulerRotation.x: 90; scale: Qt.vector3d(0.7, 0.3, 0.7) }
                Model { objectName: "Wheel"; source: "#Cylinder"; pickable: true; materials: rubber
                        position: Qt.vector3d(150, -30, 115); eulerRotation.x: 90; scale: Qt.vector3d(0.7, 0.3, 0.7) }
                Model { objectName: "Wheel"; source: "#Cylinder"; pickable: true; materials: rubber
                        position: Qt.vector3d(-150, -30, -115); eulerRotation.x: 90; scale: Qt.vector3d(0.7, 0.3, 0.7) }
                Model { objectName: "Wheel"; source: "#Cylinder"; pickable: true; materials: rubber
                        position: Qt.vector3d(-50, -30, -115); eulerRotation.x: 90; scale: Qt.vector3d(0.7, 0.3, 0.7) }
                Model { objectName: "Wheel"; source: "#Cylinder"; pickable: true; materials: rubber
                        position: Qt.vector3d(50, -30, -115); eulerRotation.x: 90; scale: Qt.vector3d(0.7, 0.3, 0.7) }
                Model { objectName: "Wheel"; source: "#Cylinder"; pickable: true; materials: rubber
                        position: Qt.vector3d(150, -30, -115); eulerRotation.x: 90; scale: Qt.vector3d(0.7, 0.3, 0.7) }
            }
        }
    }

    // Dragging turns the view; a tap without a drag picks the part under the finger.
    MouseArea {
        id: area
        anchors.fill: parent
        property real lastX: 0
        property bool dragged: false
        onPressed: function(mouse) { lastX = mouse.x; dragged = false }
        onPositionChanged: function(mouse) {
            if (Math.abs(mouse.x - lastX) > 2)
                dragged = true
            root.heading -= (mouse.x - lastX) * 0.4
            lastX = mouse.x
        }
        onReleased: function(mouse) {
            if (dragged)
                return
            const hit = view.pick(mouse.x, mouse.y)
            root.selected = hit.objectHit ? hit.objectHit.objectName : ""
        }
    }

    Timer {
        interval: 50; repeat: true
        running: !area.pressed
        onTriggered: root.heading += 0.5
    }

    Rectangle {
        x: 16; y: 16
        width: label.implicitWidth + 24; height: 36; radius: 6
        color: "#c0141c24"
        Text {
            id: label
            anchors.centerIn: parent
            text: root.selected ? "Selected: " + root.selected : "Tap a part of the vehicle"
            color: "#e6e6e6"; font.pixelSize: 16
        }
    }
}
)QML";

int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    QString grabFile;
    for (int i = 1; i + 1 < argc; ++i)
        if (QString::fromLocal8Bit(argv[i]) == QLatin1String("--grab"))
            grabFile = QString::fromLocal8Bit(argv[i + 1]);

    QQuickView view;
    view.setResizeMode(QQuickView::SizeRootObjectToView);
    QQmlComponent component(view.engine());
    component.setData(QByteArray(kDocument), QUrl(QStringLiteral("qrc:/vehicle_view.qml")));
    auto *root = qobject_cast<QQuickItem *>(component.create());
    if (!root) {
        std::fprintf(stderr, "%s\n", qPrintable(component.errorString()));
        return 1;
    }
    root->setParentItem(view.contentItem());
    view.resize(800, 480);
    view.setTitle(QStringLiteral("Vehicle View"));
    view.show();

    if (!grabFile.isEmpty()) {
        QTimer::singleShot(3000, &app, [&] {
            root->setProperty("selected", QStringLiteral("Turret"));
            QTimer::singleShot(200, &app, [&] {
                const QImage image = view.grabWindow();
                if (!image.save(grabFile))
                    std::fprintf(stderr, "could not save %s\n", qPrintable(grabFile));
                app.quit();
            });
        });
    }
    return app.exec();
}
