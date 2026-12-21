// MIT License - see LICENSE
import QtQuick 2.15

// One of the readings under the current weather.
Item {
    property string label: ""
    property string reading: ""
    width: 160
    height: 80
    Text {
        text: parent.label
        color: "#c8ffffff"
        font.pixelSize: 22
    }
    Text {
        y: 28
        text: parent.reading
        color: "white"
        font.pixelSize: 38
        font.bold: true
    }
}
