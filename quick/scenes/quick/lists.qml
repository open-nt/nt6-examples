import QtQuick

Rectangle {
    width: 320; height: 180; color: "white"
    ListView {
        anchors.fill: parent; anchors.margins: 10
        clip: true
        focus: true
        currentIndex: 1
        model: ListModel {
            ListElement { name: "Coolant temperature"; level: "Warning" }
            ListElement { name: "Hydraulic pressure"; level: "Caution" }
            ListElement { name: "Battery voltage"; level: "Advisory" }
            ListElement { name: "Cabin pressure"; level: "Advisory" }
            ListElement { name: "Fuel filter"; level: "Caution" }
        }
        highlight: Rectangle { color: "lightsteelblue" }
        delegate: Text {
            required property string name
            required property string level
            width: ListView.view.width; height: 32
            verticalAlignment: Text.AlignVCenter; leftPadding: 8
            text: level + ": " + name
            font.bold: ListView.isCurrentItem
        }
    }
}
