import QtQuick
import QtQuick.Controls

Pane {
    width: 620; height: 230
    Row {
        spacing: 28
        Column {
            spacing: 16; width: 230
            Slider { width: parent.width; value: 0.4 }
            RangeSlider { width: parent.width; first.value: 0.25; second.value: 0.75 }
            ProgressBar { width: parent.width; value: 0.65 }
            SpinBox { value: 42 }
        }
        Column {
            spacing: 14; width: 150
            TextField { width: parent.width; text: "Text field" }
            TextField { width: parent.width; placeholderText: "Placeholder" }
            ComboBox { width: parent.width; model: ["Medium"] }
        }
        Column {
            spacing: 10
            Dial { width: 100; height: 100; value: 0.65 }
            Tumbler { width: 90; height: 84; model: 12; currentIndex: 5; visibleItemCount: 3 }
        }
    }
}
