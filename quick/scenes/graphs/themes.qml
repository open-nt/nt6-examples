import QtQuick
import QtGraphs

Rectangle {
    id: root
    property bool dark: false
    width: 760; height: 420
    color: dark ? "#1c1c1e" : "#ffffff"
    readonly property var names: ["QtGreen", "QtGreenNeon", "MixSeries", "OrangeSeries",
                                  "YellowSeries", "BlueSeries", "PurpleSeries", "GreySeries"]
    Grid {
        anchors.centerIn: parent
        columns: 4; spacing: 8
        Repeater {
            model: root.names
            Column {
                required property string modelData
                spacing: 2
                Text { text: modelData; font.pixelSize: 13; color: root.dark ? "white" : "#222222"; leftPadding: 6 }
                GraphsView {
                    width: 178; height: 176
                    marginLeft: 6; marginRight: 6; marginTop: 6; marginBottom: 6
                    theme: GraphsTheme {
                        colorScheme: root.dark ? GraphsTheme.ColorScheme.Dark : GraphsTheme.ColorScheme.Light
                        theme: GraphsTheme.Theme[modelData]
                    }
                    axisX: BarCategoryAxis { categories: ["1"]; visible: false }
                    axisY: ValueAxis { max: 10; visible: false }
                    BarSeries {
                        BarSet { values: [5] } BarSet { values: [8] } BarSet { values: [6] }
                        BarSet { values: [9] } BarSet { values: [4] }
                    }
                }
            }
        }
    }
}
