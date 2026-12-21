import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Page {
    id: page
    width: 560; height: 420

    header: TabBar {
        id: tabs
        TabButton { text: "Buttons" }
        TabButton { text: "Values" }
        TabButton { text: "List" }
    }

    StackLayout {
        anchors.fill: parent; anchors.margins: 16
        currentIndex: tabs.currentIndex

        ColumnLayout {
            RowLayout {
                Layout.fillHeight: false
                spacing: 12
                Button { text: "Button"; onClicked: status.text = "Clicked" }
                Button { text: "Highlighted"; highlighted: true; onClicked: about.open() }
                Button { text: "Disabled"; enabled: false }
            }
            RowLayout {
                Layout.fillHeight: false
                spacing: 12
                CheckBox { text: "Check box"; checked: true }
                RadioButton { text: "Metric"; checked: true }
                RadioButton { text: "Imperial" }
            }
            Switch { text: "Switch"; checked: true; onToggled: status.text = checked ? "On" : "Off" }
            DelayButton { text: "Hold me"; onActivated: status.text = "Held" }
            Item { Layout.fillHeight: true }
        }

        ColumnLayout {
            RowLayout {
                Layout.fillHeight: false
                spacing: 24
                Dial { id: dial; value: 0.4 }
                ColumnLayout {
                    Slider { Layout.fillWidth: true; value: dial.value; onMoved: dial.value = value }
                    ProgressBar { Layout.fillWidth: true; value: dial.value }
                    RangeSlider { Layout.fillWidth: true; first.value: 0.2; second.value: 0.7 }
                }
            }
            RowLayout {
                Layout.fillHeight: false
                spacing: 12
                SpinBox { value: 42 }
                ComboBox { model: ["Low", "Medium", "High"]; currentIndex: 1 }
                TextField { Layout.fillWidth: true; placeholderText: "Type here" }
            }
            Item { Layout.fillHeight: true }
        }

        ListView {
            id: list
            clip: true
            model: 100
            delegate: ItemDelegate {
                width: ListView.view.width
                text: "Waypoint " + (index + 1)
                highlighted: ListView.isCurrentItem
                onClicked: { list.currentIndex = index; status.text = text; }
            }
            ScrollBar.vertical: ScrollBar {}
        }
    }

    footer: ToolBar { Label { id: status; x: 12; anchors.verticalCenter: parent.verticalCenter; text: "Ready" } }

    Dialog {
        id: about
        title: "Quick Gallery"
        anchors.centerIn: parent
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel
        Label { text: "Drawn with Nt Quick." }
        onAccepted: status.text = "Accepted"
        onRejected: status.text = "Rejected"
    }
}
