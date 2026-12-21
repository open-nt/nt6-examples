import QtQuick
import QtGraphs

Plot {
    id: plot
    PieSeries {
        pieSize: 0.85; holeSize: 0.55
        PieSlice { value: 68 }
        PieSlice { value: 20 }
        PieSlice { value: 12 }
    }
    Text { anchors.centerIn: parent; text: "68 %"; font.pixelSize: 32; color: plot.dark ? "white" : "#222222" }
}
