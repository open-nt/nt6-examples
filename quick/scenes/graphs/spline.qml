import QtQuick
import QtGraphs

Plot {
    axisX: ValueAxis { max: 10; tickInterval: 2; labelDecimals: 0 }
    axisY: ValueAxis { min: -4; max: 4; tickInterval: 2; labelDecimals: 0 }
    SplineSeries { id: curve; width: 3 }
    ScatterSeries { id: knots }
    Component.onCompleted: {
        const y = [0, 2.4, 3.2, 1.0, -2.0, -3.1, -1.4, 1.6, 2.9, 1.2, -0.6];
        for (let i = 0; i < y.length; ++i) { curve.append(i, y[i]); knots.append(i, y[i]); }
    }
}
