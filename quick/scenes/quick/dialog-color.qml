import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs

Item {
    width: 480; height: 420
    property bool ready: false
    onReadyChanged: dialog.open()
    Rectangle { anchors.fill: parent; color: "#f4f6f8" }
    ColorDialog { id: dialog; selectedColor: "steelblue" }
}
