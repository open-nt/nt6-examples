import QtQuick
import QtGraphs

Plot {
    PieSeries {
        pieSize: 0.7
        PieSlice { label: "Radio"; value: 42; labelVisible: true; exploded: true }
        PieSlice { label: "Compute"; value: 27; labelVisible: true }
        PieSlice { label: "Display"; value: 19; labelVisible: true }
        PieSlice { label: "Standby"; value: 12; labelVisible: true }
    }
}
