import QtQuick

Rectangle {
    width: 320; height: 200
    property int count: 3
    Rectangle {
        anchors.centerIn: parent
        width: 160; height: 48; radius: 8
        color: area.pressed ? Qt.darker("steelblue") : "steelblue"
        Text { anchors.centerIn: parent; text: "Pressed " + count + " times"; color: "white" }
        MouseArea { id: area; anchors.fill: parent; onClicked: count++ }
    }
}
