import QtQuick
import QtGraphs

Plot {
    axisX: ValueAxis { max: 12; tickInterval: 2; labelDecimals: 0; titleText: "Hour" }
    axisY: ValueAxis { max: 40; tickInterval: 10; labelDecimals: 0 }
    LineSeries { id: inside; width: 3; name: "Inside" }
    LineSeries { id: outside; width: 3; name: "Outside" }
    Component.onCompleted: {
        const a = [21, 22, 21, 23, 25, 27, 28, 28, 27, 25, 24, 23, 22];
        const b = [12, 11, 13, 17, 22, 27, 31, 34, 33, 29, 24, 19, 16];
        for (let i = 0; i < a.length; ++i) { inside.append(i, a[i]); outside.append(i, b[i]); }
    }
}
