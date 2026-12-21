import QtQuick
import QtQuick.Controls

Pane {
    width: 620; height: 200
    Column {
        spacing: 14
        Row {
            spacing: 12
            Button { text: "Button" }
            Button { text: "Highlighted"; highlighted: true }
            Button { text: "Checked"; checkable: true; checked: true }
            Button { text: "Disabled"; enabled: false }
            ToolButton { text: "Tool" }
            RoundButton { text: "+" }
        }
        Row {
            spacing: 18
            CheckBox { text: "On"; checked: true }
            CheckBox { text: "Partly"; tristate: true; checkState: Qt.PartiallyChecked }
            CheckBox { text: "Off" }
            RadioButton { text: "First"; checked: true }
            RadioButton { text: "Second" }
        }
        Row {
            spacing: 18
            Switch { text: "On"; checked: true }
            Switch { text: "Off" }
            Switch { text: "Disabled"; enabled: false }
            DelayButton { text: "Hold"; progress: 0.6 }
        }
    }
}
