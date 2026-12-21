import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs

Item {
    width: 640; height: 480
    property bool ready: false
    onReadyChanged: dialog.open()
    Rectangle { anchors.fill: parent; color: "#f4f6f8" }
    FileDialog {
        id: dialog
        title: "Open a route"
        currentFolder: "file:///tmp/nt-render-routes"
        nameFilters: ["Routes (*.gpx *.kml)", "All files (*)"]
    }
}
