// MIT License - see LICENSE
import QtQuick 2.15

// A key of the keyboard. The space around the cap belongs to the key, so that no touch falls between two.
Item {
    id: key
    property string letter: ""
    height: 98
    Rectangle {
        x: 4
        y: 4
        width: key.width - 8
        height: 90
        radius: 12
        color: touch.pressed ? (Weather.day ? "#2873c4" : "#7cc0f2") : Weather.day ? "#ffffff" : "#2a3b56"
        Text {
            anchors.centerIn: parent
            text: key.letter === " " ? "space" : key.letter
            color: touch.pressed === Weather.day ? "#ffffff" : "#16283a"
            font.pixelSize: 38
        }
    }
    MouseArea {
        id: touch
        anchors.fill: parent
        onClicked: Weather.type(key.letter)
    }
}
