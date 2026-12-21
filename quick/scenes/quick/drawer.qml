import QtQuick
import QtQuick.Controls

Item {
    id: root
    width: 400; height: 300
    property bool ready: false
    onReadyChanged: drawer.open()
    Rectangle { anchors.fill: parent }
    ListView {
        anchors.fill: parent
        model: 50
        delegate: ItemDelegate { text: "Waypoint " + index; width: ListView.view.width }
    }
    Drawer {
        id: drawer
        width: 180; height: root.height
        Column {
            width: drawer.width
            Repeater { model: ["Map", "Routes", "Tracks", "Settings"]
                ItemDelegate { text: modelData; width: drawer.width; highlighted: index === 1 } }
        }
    }
}
