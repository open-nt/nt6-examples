import QtQuick
import QtQuick.Controls

Pane {
    width: 620; height: 230
    Row {
        spacing: 20
        Column {
            spacing: 0
            TabBar { width: 260; TabButton { text: "Map" } TabButton { text: "Radio" } TabButton { text: "Log" } }
            SwipeView {
                id: pages; width: 260; height: 120; clip: true; currentIndex: 1
                Rectangle { color: "#dbe8f4" }
                Rectangle { color: "#d5efe8"; Text { anchors.centerIn: parent; text: "The second page" } }
                Rectangle { color: "#f7e5d4" }
            }
            PageIndicator { anchors.horizontalCenter: parent.horizontalCenter; count: 3; currentIndex: 1 }
        }
        GroupBox {
            title: "Units"
            Column { RadioButton { text: "Metric"; checked: true } RadioButton { text: "Imperial" } }
        }
        SplitView {
            width: 170; height: 160
            Rectangle { SplitView.preferredWidth: 70; color: "#dbe8f4" }
            Rectangle { SplitView.fillWidth: true; color: "#f7e5d4" }
        }
    }
}
