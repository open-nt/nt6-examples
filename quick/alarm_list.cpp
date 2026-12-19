// MIT License - see LICENSE
/*!
    \page alarm-list.html
    \title Alarm List
    \brief A vehicle alarm list in QML: a ListView of a ListModel that C++ adds to.

    A crew station's alarm list written in QML: a \c ListView of a \c ListModel, with a header, a highlight on
    the current alarm that the arrow keys move, and rows that the finger or the mouse flicks. A timer in C++
    raises a new alarm every two seconds by calling the model's \c insert(), so the newest alarm comes first.

    \badcode
    alarm_list                    shows the list until the window is closed
    alarm_list --grab list.png    shows it for three seconds, saves a picture of the window and quits
    \endcode

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target alarm_list
    build/alarm_list
    \endcode

    \section1 Classes used

    QAbstractItemModel, QGuiApplication, QImage, QQmlComponent, QQuickItem, QQuickView, QTimer, QVariantMap.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/quick/alarm_list.cpp}{quick/alarm_list.cpp}
*/
#include <QAbstractItemModel>
#include <QGuiApplication>
#include <QImage>
#include <QQmlComponent>
#include <QQuickItem>
#include <QQuickView>
#include <QTimer>
#include <QVariantMap>

#include <cstdio>

static const char *const kDocument = R"QML(
import QtQuick

Rectangle {
    width: 480; height: 320
    color: "#1b1f24"

    ListModel {
        id: alarms
        ListElement { name: "Hydraulic pressure low"; level: "Warning"; time: "10:02" }
        ListElement { name: "Coolant temperature high"; level: "Caution"; time: "09:58" }
        ListElement { name: "Rear door open"; level: "Advisory"; time: "09:41" }
    }

    ListView {
        id: list
        anchors.fill: parent
        anchors.margins: 8
        clip: true
        focus: true
        model: alarms
        spacing: 4
        highlightMoveDuration: 120
        header: Text {
            width: list.width; height: 36
            text: "Alarms (" + list.count + ")"
            color: "#e6e6e6"; font.pixelSize: 20; font.bold: true
            verticalAlignment: Text.AlignVCenter
        }
        highlight: Rectangle { color: "#2f6fb2"; radius: 4 }
        delegate: Rectangle {
            required property string name
            required property string level
            required property string time
            required property int index
            width: ListView.view.width; height: 40
            radius: 4
            color: ListView.isCurrentItem ? "transparent" : "#262b31"
            Rectangle {
                width: 6; height: parent.height; radius: 2
                color: level === "Warning" ? "#e5484d" : level === "Caution" ? "#f5a524" : "#3e9b4f"
            }
            Text {
                x: 16; anchors.verticalCenter: parent.verticalCenter
                text: name; color: "#e6e6e6"; font.pixelSize: 16
            }
            Text {
                anchors.right: parent.right; anchors.rightMargin: 12; anchors.verticalCenter: parent.verticalCenter
                text: level + "  " + time; color: "#9aa4ad"; font.pixelSize: 14
            }
            MouseArea { anchors.fill: parent; onClicked: list.currentIndex = index }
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
    component.setData(QByteArray(kDocument), QUrl(QStringLiteral("qrc:/alarm_list.qml")));
    auto *root = qobject_cast<QQuickItem *>(component.create());
    if (!root) {
        std::fprintf(stderr, "%s\n", qPrintable(component.errorString()));
        return 1;
    }
    root->setParentItem(view.contentItem());
    view.resize(480, 320);
    view.setTitle(QStringLiteral("Alarms"));
    view.show();

    // New alarms come in from C++, newest first.
    QAbstractItemModel *alarms = root->findChild<QAbstractItemModel *>();
    const char *const raised[] = {"GPS signal lost", "Fuel level low", "Track tension low", "Turret drive fault"};
    int next = 0;
    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&] {
        if (!alarms)
            return;
        QVariantMap alarm;
        alarm.insert(QStringLiteral("name"), QString::fromLatin1(raised[next % 4]));
        alarm.insert(QStringLiteral("level"), next % 2 ? QStringLiteral("Caution") : QStringLiteral("Warning"));
        alarm.insert(QStringLiteral("time"), QStringLiteral("10:%1").arg(10 + next, 2, 10, QLatin1Char('0')));
        QMetaObject::invokeMethod(alarms, "insert", Q_ARG(int, 0), Q_ARG(QVariant, alarm));
        ++next;
    });
    timer.start(2000);

    if (!grabFile.isEmpty()) {
        QTimer::singleShot(3000, &app, [&] {
            const QImage image = view.grabWindow();
            if (!image.save(grabFile))
                std::fprintf(stderr, "could not save %s\n", qPrintable(grabFile));
            app.quit();
        });
    }
    return app.exec();
}
