import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Page {
    width: 360; height: 240
    header: ToolBar { Label { text: "Settings"; anchors.centerIn: parent } }
    ColumnLayout {
        anchors.fill: parent; anchors.margins: 12
        Switch { id: wifi; text: "Wi-Fi"; checked: true }
        Slider { Layout.fillWidth: true; enabled: wifi.checked; value: 0.6 }
        ComboBox { model: ["Low", "Medium", "High"] }
        Button { text: "Apply" }
    }
}
