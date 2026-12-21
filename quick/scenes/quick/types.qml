import QtQuick

Rectangle {
    width: 640; height: 210; color: "white"
    Row {
        anchors.centerIn: parent
        spacing: 28
        component Caption: Text { font.pixelSize: 12; color: "#555555"; anchors.horizontalCenter: parent.horizontalCenter }
        Column {
            spacing: 14
            Rectangle {
                width: 120; height: 120; radius: 16; border.width: 3; border.color: "#0f4c5c"
                gradient: Gradient {
                    GradientStop { position: 0; color: "#5fd3bc" }
                    GradientStop { position: 1; color: "#157a6e" }
                }
            }
            Caption { text: "Rectangle, Gradient" }
        }
        Column {
            spacing: 14
            Item {
                width: 120; height: 120
                Rectangle { anchors.centerIn: parent; width: 84; height: 84; color: "steelblue"; rotation: 20 }
                Rectangle { anchors.centerIn: parent; width: 84; height: 84; color: "orange"; opacity: 0.6; rotation: -20 }
            }
            Caption { text: "rotation, opacity" }
        }
        Column {
            spacing: 14
            Item {
                width: 120; height: 120
                Text {
                    anchors.fill: parent; wrapMode: Text.WordWrap; elide: Text.ElideRight; maximumLineCount: 5
                    horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
                    text: "Text wraps at words, and what does not fit in the lines it may use is elided at its end"
                    font.pixelSize: 15
                }
            }
            Caption { text: "Text" }
        }
        Column {
            spacing: 14
            Grid {
                columns: 4; spacing: 6; width: 120; height: 120
                Repeater {
                    model: 16
                    Rectangle { width: 25; height: 25; radius: index % 4 * 4; color: Qt.hsva(index / 16, 0.6, 0.85, 1) }
                }
            }
            Caption { text: "Grid, Repeater" }
        }
    }
}
