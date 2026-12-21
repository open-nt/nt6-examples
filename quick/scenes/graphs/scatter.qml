import QtQuick
import QtGraphs

Plot {
    axisX: ValueAxis { max: 10; tickInterval: 2; labelDecimals: 0 }
    axisY: ValueAxis { max: 10; tickInterval: 2; labelDecimals: 0 }
    ScatterSeries { id: near }
    ScatterSeries {
        id: far
        pointDelegate: Rectangle {
            property color pointColor
            width: 12; height: 12; rotation: 45; color: pointColor
        }
    }
    Component.onCompleted: {
        near.append([Qt.point(1, 2.2), Qt.point(1.7, 3.1), Qt.point(2.2, 2.4), Qt.point(2.6, 3.8), Qt.point(3.1, 3),
                     Qt.point(3.5, 4.4), Qt.point(4.2, 3.7), Qt.point(4.6, 4.9)]);
        far.append([Qt.point(5.2, 7), Qt.point(5.9, 6.2), Qt.point(6.4, 7.9), Qt.point(7, 6.8), Qt.point(7.6, 8.4),
                    Qt.point(8.1, 7.3), Qt.point(8.9, 8.8)]);
    }
}
