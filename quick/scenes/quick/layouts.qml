import QtQuick
import QtQuick.Layouts

Rectangle {
    width: 560; height: 230; color: "white"
    component Cell: Rectangle {
        property string name
        color: "#5b8db8"; radius: 4
        implicitWidth: 90; implicitHeight: 34
        Text { anchors.centerIn: parent; text: name; color: "white"; font.pixelSize: 12 }
    }
    ColumnLayout {
        anchors.fill: parent; anchors.margins: 12
        spacing: 8
        RowLayout {
            spacing: 8
            Layout.fillHeight: false
            Cell { name: "implicit" }
            Cell { name: "fillWidth"; Layout.fillWidth: true; color: "#157a6e" }
            Cell { name: "preferred 130"; Layout.preferredWidth: 130; color: "#c7702e" }
        }
        GridLayout {
            columns: 3; columnSpacing: 8; rowSpacing: 8
            Cell { name: "rowSpan 2"; Layout.rowSpan: 2; Layout.fillHeight: true }
            Cell { name: "columnSpan 2"; Layout.columnSpan: 2; Layout.fillWidth: true; color: "#157a6e" }
            Cell { name: "stretch 1"; Layout.fillWidth: true; Layout.fillHeight: true; Layout.horizontalStretchFactor: 1; color: "#7a5ba8" }
            Cell { name: "stretch 2"; Layout.fillWidth: true; Layout.fillHeight: true; Layout.horizontalStretchFactor: 2; color: "#7a5ba8" }
        }
    }
}
