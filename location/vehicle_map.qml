// MIT License - see LICENSE
//
// A vehicle on a map: PositionSource replays a recorded drive through Brisbane (drive.nmea), and the map follows it
// with its trail, a checkpoint and a no-go area drawn on top; SatelliteSource reads the satellites from the same log.
import QtQuick
import QtPositioning
import QtLocation

Rectangle {
    id: root
    width: 800
    height: 600
    color: "#202428"

    readonly property var base: QtPositioning.coordinate(-27.4698, 153.0251)
    readonly property var checkpoint: QtPositioning.coordinate(-27.4745, 153.0196)

    PositionSource {
        id: gps
        nmeaSource: "qrc:/drive.nmea"
        active: true
        onPositionChanged: {
            const here = position.coordinate
            if (!here.isValid)
                return
            trail.addCoordinate(here)
            if (follow.checked)
                view.map.center = here
        }
    }

    SatelliteSource {
        id: satellites
        name: "nmea"
        active: true
        PluginParameter { name: "nmea.source"; value: "qrc:/drive.nmea" }
    }

    MapView {
        id: view
        anchors.fill: parent
        map.plugin: Plugin {
            name: "osm"
            PluginParameter { name: "osm.useragent"; value: "Nt6Examples vehicle_map" }
            // The tests draw the map without asking the tile servers.
            PluginParameter { name: "nt.mapping.network"; value: tilesFromNetwork }
        }
        map.zoomLevel: 15
        map.center: QtPositioning.coordinate(-27.4720, 153.0230)

        MapRectangle {
            parent: view.map
            topLeft: QtPositioning.coordinate(-27.4770, 153.0250)
            bottomRight: QtPositioning.coordinate(-27.4800, 153.0300)
            color: "#55d03030"
            border.width: 2
            border.color: "#d03030"
        }
        MapCircle {
            parent: view.map
            center: root.checkpoint
            radius: 120
            color: "#4430a0ff"
            border.width: 2
            border.color: "#3070e0"
        }
        MapPolyline {
            id: trail
            parent: view.map
            line.width: 5
            line.color: "#f0a020"
        }
        MapQuickItem {
            parent: view.map
            coordinate: gps.position.coordinate
            anchorPoint.x: 12
            anchorPoint.y: 12
            sourceItem: Rectangle {
                width: 24
                height: 24
                radius: 12
                color: "#e03c31"
                border.color: "white"
                border.width: 3
                rotation: gps.position.directionValid ? gps.position.direction : 0
                Rectangle { x: 10; y: 1; width: 4; height: 8; color: "white" }
            }
        }
    }

    Rectangle {
        id: panel
        x: 12
        y: 12
        width: 290
        height: column.height + 20
        radius: 6
        color: "#e6ffffff"
        Column {
            id: column
            x: 10
            y: 10
            spacing: 4
            Text {
                font.bold: true
                text: "Callsign 1"
            }
            Text {
                text: gps.position.coordinate.isValid
                      ? gps.position.coordinate.toString(QtPositioning.DegreesMinutesWithHemisphere)
                      : "Waiting for a fix"
            }
            Text {
                text: "Speed " + (gps.position.speedValid ? (gps.position.speed * 3.6).toFixed(0) : "-") + " km/h, heading "
                      + (gps.position.directionValid ? gps.position.direction.toFixed(0) : "-") + "°"
            }
            Text {
                text: "Satellites " + satellites.satellitesInUse.length + " in use of "
                      + satellites.satellitesInView.length + " in view"
            }
            Text {
                text: gps.position.coordinate.isValid
                      ? (gps.position.coordinate.distanceTo(root.base) / 1000).toFixed(2) + " km from base, bearing "
                        + root.base.azimuthTo(gps.position.coordinate).toFixed(0) + "°"
                      : ""
            }
            Text {
                color: "#3070e0"
                font.bold: true
                text: gps.position.coordinate.isValid
                      && gps.position.coordinate.distanceTo(root.checkpoint) <= 120 ? "At the checkpoint" : ""
            }
        }
    }

    Rectangle {
        id: follow
        property bool checked: true
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.margins: 12
        width: 110
        height: 32
        radius: 6
        color: checked ? "#3070e0" : "#e6ffffff"
        Text {
            anchors.centerIn: parent
            color: follow.checked ? "white" : "black"
            text: follow.checked ? "Following" : "Follow"
        }
        MouseArea {
            anchors.fill: parent
            onClicked: follow.checked = !follow.checked
        }
    }
}
