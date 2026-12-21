import QtQuick
import QtGraphs

GraphsView {
    width: 400; height: 300
    theme: GraphsTheme { colorScheme: GraphsTheme.ColorScheme.Dark; theme: GraphsTheme.Theme.BlueSeries }
    axisX: ValueAxis { max: 4; titleText: "Time (s)" }
    axisY: ValueAxis { max: 8; subTickCount: 1 }
    LineSeries {
        XYPoint { x: 0; y: 1 } XYPoint { x: 1; y: 3 } XYPoint { x: 2; y: 2 } XYPoint { x: 4; y: 7 }
    }
    ScatterSeries { id: samples; selectable: true }
    Component.onCompleted: samples.append([Qt.point(1, 5), Qt.point(3, 4)])
}
