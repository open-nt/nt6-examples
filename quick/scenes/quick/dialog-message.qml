import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs

Item {
    width: 480; height: 260
    property bool ready: false
    onReadyChanged: dialog.open()
    Rectangle { anchors.fill: parent; color: "#f4f6f8" }
    MessageDialog {
        id: dialog
        text: "The route has been modified."
        informativeText: "Do you want to save your changes?"
        buttons: MessageDialog.Save | MessageDialog.Discard | MessageDialog.Cancel
    }
}
