import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs

Item {
    width: 560; height: 480
    property bool ready: false
    onReadyChanged: dialog.open()
    Rectangle { anchors.fill: parent; color: "#f4f6f8" }
    FontDialog { id: dialog }
}
