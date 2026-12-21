import QtQuick
import QtGraphs

Plot {
    marginRight: 32
    axisX: DateTimeAxis { min: new Date("2026-01-01T00:00:00Z"); max: new Date("2026-05-01T00:00:00Z")
                          tickInterval: 4; labelFormat: "d MMM" }
    axisY: ValueAxis { max: 100; tickInterval: 25; labelDecimals: 0 }
    LineSeries { id: line; width: 3 }
    Component.onCompleted: {
        const y = [22, 30, 27, 41, 48, 45, 58, 66, 61, 74, 82, 88];
        const start = new Date("2026-01-01T00:00:00Z").getTime();
        for (let i = 0; i < y.length; ++i) line.append(start + i * 10.9 * 86400000, y[i]);
    }
}
