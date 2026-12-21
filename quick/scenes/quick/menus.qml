import QtQuick
import QtQuick.Controls

Item {
    width: 400; height: 300
    property bool ready: false
    onReadyChanged: file.open()
    Rectangle { anchors.fill: parent }
    MenuBar {
        id: bar
        width: parent.width
        Menu {
            id: file
            title: "File"
            Action { text: "Open" }
            Action { text: "Save" }
            MenuSeparator {}
            Menu { title: "Recent"; MenuItem { text: "route.gpx" } }
        }
        Menu { title: "View"; Action { text: "Zoom in" } }
    }
    ListView {
        y: 40; width: parent.width; height: parent.height - 40; clip: true
        model: 50
        delegate: ItemDelegate { text: "Waypoint " + index; width: ListView.view.width; highlighted: index === 2 }
        ScrollBar.vertical: ScrollBar { policy: ScrollBar.AlwaysOn }
    }
}
