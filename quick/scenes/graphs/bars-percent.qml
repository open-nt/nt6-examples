import QtQuick
import QtGraphs

Plot {
    axisX: BarCategoryAxis { categories: ["Q1", "Q2", "Q3", "Q4"] }
    axisY: ValueAxis { max: 100; tickInterval: 25; labelDecimals: 0 }
    BarSeries {
        barsType: BarSeries.BarsType.StackedPercent
        BarSet { label: "Air"; values: [4, 6, 7, 5] }
        BarSet { label: "Road"; values: [6, 5, 8, 9] }
        BarSet { label: "Sea"; values: [3, 4, 4, 6] }
    }
}
