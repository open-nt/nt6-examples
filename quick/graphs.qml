import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtGraphs

Rectangle {
    id: root
    width: 760; height: 520
    color: dark.checked ? "#1c1c1e" : "#ffffff"
    readonly property color ink: dark.checked ? "white" : "#222222"
    property int second: 0
    property real load: 50

    component Theme: GraphsTheme {
        colorScheme: dark.checked ? GraphsTheme.ColorScheme.Dark : GraphsTheme.ColorScheme.Light
        theme: GraphsTheme.Theme.BlueSeries
    }

    function step() {
        load = Math.max(5, Math.min(95, load + (Math.random() - 0.5) * 24));
        line.append(second, load);
        if (line.count > 61)
            line.remove(0);
        time.max = Math.max(60, second);
        time.min = time.max - 60;
        bars.values = [load, 100 - load, Math.abs(load - 50) * 2];
        used.value = load;
        free.value = 100 - load;
        ++second;
    }

    Component.onCompleted: { for (let i = 0; i < 45; ++i) step(); }
    Timer { interval: 250; running: true; repeat: true; onTriggered: root.step() }

    ColumnLayout {
        anchors.fill: parent; anchors.margins: 12
        RowLayout {
            Layout.fillHeight: false
            Text { text: "Load"; font.pixelSize: 20; font.bold: true; color: root.ink; Layout.fillWidth: true }
            Text { text: "Dark"; color: root.ink }
            Switch { id: dark }
        }
        GraphsView {
            Layout.fillWidth: true; Layout.fillHeight: true
            theme: Theme {}
            axisX: ValueAxis { id: time; max: 60; tickInterval: 10; labelDecimals: 0; titleText: "Seconds" }
            axisY: ValueAxis { max: 100; tickInterval: 25; labelDecimals: 0; titleText: "Load (%)" }
            LineSeries { id: line; width: 3 }
        }
        RowLayout {
            Layout.fillHeight: false
            GraphsView {
                Layout.fillWidth: true; Layout.preferredHeight: 200
                theme: Theme {}
                axisX: BarCategoryAxis { categories: ["Used", "Free", "Imbalance"] }
                axisY: ValueAxis { max: 100; tickInterval: 50; labelDecimals: 0 }
                BarSeries { BarSet { id: bars; values: [0, 0, 0] } }
            }
            GraphsView {
                Layout.preferredWidth: 220; Layout.preferredHeight: 200
                theme: Theme {}
                PieSeries {
                    pieSize: 0.9; holeSize: 0.6
                    PieSlice { id: used; value: 1 }
                    PieSlice { id: free; value: 1 }
                }
                Text {
                    anchors.centerIn: parent
                    text: Math.round(root.load) + " %"; font.pixelSize: 24; color: root.ink
                }
            }
        }
    }
}
