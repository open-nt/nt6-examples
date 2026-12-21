import QtQuick
import QtQuick.Effects

Rectangle {
    width: 700; height: 190; color: "#eef2f5"
    component Badge: Rectangle {
        width: 84; height: 84; radius: 16
        gradient: Gradient {
            GradientStop { position: 0; color: "#ffb347" }
            GradientStop { position: 1; color: "#d6453d" }
        }
        Text { anchors.centerIn: parent; text: "Nt"; font.pixelSize: 36; font.bold: true; color: "white" }
    }
    component Shown: Column {
        default property alias effect: slot.data
        property string name
        spacing: 16
        Item { id: slot; width: 84; height: 84 }
        Text { anchors.horizontalCenter: parent.horizontalCenter; text: name; font.pixelSize: 12; color: "#444444" }
    }
    Rectangle { id: disc; width: 84; height: 84; radius: 42; visible: false; layer.enabled: true }
    Row {
        anchors.centerIn: parent; spacing: 30
        Shown { name: "Source"; Badge {} }
        Shown { name: "Shadow"
            Badge { id: a; visible: false }
            MultiEffect { source: a; anchors.fill: a; shadowEnabled: true; shadowBlur: 0.6; shadowVerticalOffset: 6 } }
        Shown { name: "Blur"
            Badge { id: b; visible: false }
            MultiEffect { source: b; anchors.fill: b; blurEnabled: true; blur: 0.5; blurMax: 32 } }
        Shown { name: "Colorization"
            Badge { id: c; visible: false }
            MultiEffect { source: c; anchors.fill: c; colorization: 1; colorizationColor: "#2f80c2" } }
        Shown { name: "Saturation"
            Badge { id: d; visible: false }
            MultiEffect { source: d; anchors.fill: d; saturation: -1 } }
        Shown { name: "Mask"
            Badge { id: e; visible: false }
            MultiEffect { source: e; anchors.fill: e; maskEnabled: true; maskSource: disc } }
    }
}
