import QtQuick
import QtGraphs

Plot {
    axisX: ValueAxis { max: 8; tickInterval: 2; labelDecimals: 0 }
    axisY: ValueAxis { max: 10; tickInterval: 2; labelDecimals: 0 }
    AreaSeries { upperSeries: high; lowerSeries: low }
    LineSeries { id: high; visible: false }
    LineSeries { id: low; visible: false }
    Component.onCompleted: {
        const top = [5, 6.4, 7.6, 7.1, 8.3, 9.1, 8.2, 7.4, 7.9];
        const bottom = [2, 2.6, 3.4, 3.1, 4.2, 4.9, 4.1, 3, 3.3];
        for (let i = 0; i < top.length; ++i) { high.append(i, top[i]); low.append(i, bottom[i]); }
    }
}
