// MIT License - see LICENSE
/*!
    \page crew-panel.html
    \title Crew Panel
    \brief A vehicle crew panel in QML made of the second set of Qt Quick Controls.

    A crew station's panel written with Qt Quick Controls: a \c MenuBar with \c Menu, \c MenuItem, sub-menus and
    \c Action items, a \c Drawer that slides in from the left edge, and a \c SwipeView of three pages with a
    \c PageIndicator under it. The pages hold a \c ScrollView of \c SwitchDelegate and \c CheckDelegate rows, a
    \c Dial and a \c RangeSlider for the radio and the alert band, two \c Tumbler wheels for the time of the next
    report, and a \c DelayButton that must be held to arm the system. Tool tips and a \c DialogButtonBox complete
    it.

    \badcode
    crew_panel                    shows the panel until the window is closed
    crew_panel --grab panel.png   shows it for two seconds, saves a picture of the window and quits
    \endcode

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target crew_panel
    build/crew_panel
    \endcode

    \section1 Classes used

    QGuiApplication, QImage, QQmlComponent, QQuickItem, QQuickView, QTimer.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/quick/crew_panel.cpp}{quick/crew_panel.cpp}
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
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: panel
    width: 560; height: 400

    property string status: "Ready"

    ActionGroup { id: modes }
    Action { id: dayMode; text: "Day"; checkable: true; checked: true; ActionGroup.group: modes }
    Action { id: nightMode; text: "Night"; checkable: true; ActionGroup.group: modes }
    Action { id: quitAction; text: "Quit"; onTriggered: Qt.quit() }

    MenuBar {
        id: bar
        width: parent.width
        Menu {
            title: "Panel"
            MenuItem { text: "Sensors"; onTriggered: pages.currentIndex = 0 }
            MenuItem { text: "Radio"; onTriggered: pages.currentIndex = 1 }
            MenuItem { text: "Report"; onTriggered: pages.currentIndex = 2 }
            MenuSeparator {}
            Action { text: "Open navigation"; onTriggered: navigation.open() }
            MenuSeparator {}
            Action { text: "Quit"; onTriggered: quitAction.trigger() }
        }
        Menu {
            title: "View"
            Menu {
                title: "Lighting"
                Action { text: "Day"; checkable: true; checked: dayMode.checked; onTriggered: dayMode.trigger() }
                Action { text: "Night"; checkable: true; checked: nightMode.checked; onTriggered: nightMode.trigger() }
            }
            MenuItem { text: "About"; onTriggered: about.open() }
        }
    }

    SwipeView {
        id: pages
        anchors { top: bar.bottom; left: parent.left; right: parent.right; bottom: indicator.top }

        ScrollView {
            ColumnLayout {
                width: pages.width
                spacing: 0
                Repeater {
                    model: ["Thermal camera", "Laser warning", "GPS", "Radar", "Acoustic sensor", "Weather station"]
                    SwitchDelegate {
                        Layout.fillWidth: true
                        text: modelData
                        checked: true
                        onToggled: panel.status = modelData + (checked ? " on" : " off")
                    }
                }
                CheckDelegate { Layout.fillWidth: true; text: "Record sensor data"; checked: true }
                CheckDelegate { Layout.fillWidth: true; text: "Share with the section"; tristate: true }
            }
        }

        Pane {
            RowLayout {
                anchors.fill: parent
                spacing: 24
                ColumnLayout {
                    Label { text: "Volume " + Math.round(volume.value) }
                    Dial {
                        id: volume
                        from: 0; to: 10; value: 6; stepSize: 1; snapMode: Dial.SnapAlways
                        ToolTip.visible: pressed
                        ToolTip.text: "Turn to set the intercom volume"
                    }
                }
                ColumnLayout {
                    Layout.fillWidth: true
                    Label { text: "Alert band " + Math.round(band.first.value) + " to " + Math.round(band.second.value) + " km" }
                    RangeSlider {
                        id: band
                        Layout.fillWidth: true
                        from: 0; to: 50; stepSize: 1; snapMode: RangeSlider.SnapAlways
                        first.value: 5; second.value: 30
                    }
                    DelayButton {
                        text: checked ? "Armed" : "Hold to arm"
                        delay: 1500
                        onActivated: panel.status = "System armed"
                    }
                }
            }
        }

        Pane {
            ColumnLayout {
                anchors.centerIn: parent
                Label { text: "Next report at" }
                RowLayout {
                    Tumbler { id: hours; model: 24; currentIndex: 14; visibleItemCount: 3 }
                    Label { text: ":" }
                    Tumbler { id: minutes; model: ["00", "15", "30", "45"]; currentIndex: 2; visibleItemCount: 3 }
                }
                DialogButtonBox {
                    standardButtons: DialogButtonBox.Apply | DialogButtonBox.Reset
                    onApplied: panel.status = "Report at " + hours.currentIndex + ":" + minutes.model[minutes.currentIndex]
                    onReset: { hours.currentIndex = 14; minutes.currentIndex = 2 }
                }
            }
        }
    }

    PageIndicator {
        id: indicator
        anchors { bottom: footer.top; horizontalCenter: parent.horizontalCenter }
        count: pages.count
        currentIndex: pages.currentIndex
        interactive: true
        onCurrentIndexChanged: pages.currentIndex = currentIndex
    }

    ToolBar {
        id: footer
        anchors { left: parent.left; right: parent.right; bottom: parent.bottom }
        RowLayout {
            anchors.fill: parent
            ToolButton { text: "Menu"; onClicked: navigation.open() }
            ToolSeparator {}
            Label { text: panel.status; Layout.fillWidth: true }
            ToolButton { action: nightMode }
        }
    }

    Drawer {
        id: navigation
        width: 180
        ListView {
            anchors.fill: parent
            model: ["Sensors", "Radio", "Report"]
            delegate: ItemDelegate {
                required property string modelData
                required property int index
                width: ListView.view.width
                text: modelData
                highlighted: index === pages.currentIndex
                onClicked: { pages.currentIndex = index; navigation.close() }
            }
            ScrollIndicator.vertical: ScrollIndicator {}
        }
    }

    Dialog {
        id: about
        title: "Crew panel"
        x: (panel.width - width) / 2
        y: (panel.height - height) / 2
        modal: true
        standardButtons: Dialog.Ok
        Label { text: "Built with Nt Quick Controls." }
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
    component.setData(QByteArray(kDocument), QUrl(QStringLiteral("qrc:/crew_panel.qml")));
    auto *root = qobject_cast<QQuickItem *>(component.create());
    if (!root) {
        std::fprintf(stderr, "%s\n", qPrintable(component.errorString()));
        return 1;
    }
    root->setParentItem(view.contentItem());
    view.resize(560, 400);
    view.setTitle(QStringLiteral("Crew panel"));
    view.show();

    if (!grabFile.isEmpty()) {
        QTimer::singleShot(2000, &app, [&] {
            const QImage image = view.grabWindow();
            if (!image.save(grabFile))
                std::fprintf(stderr, "could not save %s\n", qPrintable(grabFile));
            app.quit();
        });
    }
    return app.exec();
}
