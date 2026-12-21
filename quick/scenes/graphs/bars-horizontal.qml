import QtQuick
import QtGraphs

Plot {
    orientation: Qt.Horizontal; axisX: BarCategoryAxis { categories: ["Q1", "Q2", "Q3", "Q4"] }
    axisY: ValueAxis { max: 10; tickInterval: 2; labelDecimals: 0 }
    BarSeries {
        barsType: BarSeries.BarsType.Groups
        BarSet { label: "Air"; values: [4, 6, 7, 5] }
        BarSet { label: "Road"; values: [6, 5, 8, 9] }
        BarSet { label: "Sea"; values: [3, 4, 4, 6] }
    }
}
