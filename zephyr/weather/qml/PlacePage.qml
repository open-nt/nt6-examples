// MIT License - see LICENSE
import QtQuick 2.15

// Sets the location: a field, the places found, and a keyboard.
Item {
    id: page
    property color ink: Weather.day ? "#16283a" : "#eaf1f8"
    property color muted: Weather.day ? "#5a6e81" : "#8da0b5"
    property color line: Weather.day ? "#d3dde7" : "#24344a"
    property color accent: Weather.day ? "#2873c4" : "#7cc0f2"

    Text {
        x: 40
        y: 34
        text: "Location"
        color: page.ink
        font.pixelSize: 38
        font.bold: true
    }
    Rectangle {
        x: 616
        y: 20
        width: 80
        height: 80
        radius: 40
        color: closeTouch.pressed ? page.line : "transparent"
        ColorizedImage {
            anchors.centerIn: parent
            source: "close-40.png"
            color: page.ink
        }
        MouseArea {
            id: closeTouch
            anchors.fill: parent
            onClicked: Weather.closePlaces()
        }
    }

    Rectangle {
        x: 32
        y: 116
        width: 656
        height: 84
        radius: 16
        color: Weather.day ? "#ffffff" : "#17243a"
        border.width: 3
        border.color: page.accent
        ColorizedImage {
            x: 22
            anchors.verticalCenter: parent.verticalCenter
            source: "search-40.png"
            color: page.muted
        }
        Text {
            id: field
            x: 80
            anchors.verticalCenter: parent.verticalCenter
            text: Weather.query === "" ? "Town or city" : Weather.query
            color: Weather.query === "" ? page.muted : page.ink
            font.pixelSize: 38
        }
        // The cursor.
        Rectangle {
            x: Weather.query === "" ? 76 : 82 + field.width
            y: 20
            width: 3
            height: 44
            color: page.accent
        }
    }

    Text {
        x: 40
        y: 220
        text: Weather.hint
        color: page.muted
        font.pixelSize: 26
    }

    PlaceModel { id: placeModel }
    Column {
        x: 0
        y: 264
        Repeater {
            model: placeModel
            Rectangle {
                width: 720
                height: 96
                color: rowTouch.pressed ? page.line : "transparent"
                Text {
                    x: 40
                    y: 8
                    width: 580
                    text: model.name
                    color: page.ink
                    font.pixelSize: 38
                    elide: Text.ElideRight
                }
                Text {
                    x: 40
                    y: 56
                    width: 580
                    text: model.region
                    color: page.muted
                    font.pixelSize: 22
                    elide: Text.ElideRight
                }
                ColorizedImage {
                    x: 636
                    y: 28
                    source: "check-40.png"
                    color: page.accent
                    visible: model.current
                }
                Rectangle {
                    x: 40
                    y: 94
                    width: 640
                    height: 2
                    color: page.line
                }
                MouseArea {
                    id: rowTouch
                    anchors.fill: parent
                    onClicked: Weather.choose(index)
                }
            }
        }
    }

    Rectangle {
        y: 868
        width: 720
        height: 412
        color: Weather.day ? "#d3dde7" : "#17243a"

        Row {
            x: 5
            y: 12
            Repeater {
                model: 10
                Key { width: 71; letter: "qwertyuiop".charAt(index) }
            }
        }
        Row {
            x: 40
            y: 110
            Repeater {
                model: 9
                Key { width: 71; letter: "asdfghjkl".charAt(index) }
            }
        }
        Row {
            x: 76
            y: 208
            Repeater {
                model: 7
                Key { width: 71; letter: "zxcvbnm".charAt(index) }
            }
        }
        Rectangle {
            x: 577
            y: 212
            width: 134
            height: 90
            radius: 12
            color: eraseTouch.pressed ? page.accent : Weather.day ? "#b4c3d1" : "#2a3b56"
            ColorizedImage {
                anchors.centerIn: parent
                source: "erase-40.png"
                color: page.ink
            }
            MouseArea {
                id: eraseTouch
                anchors.fill: parent
                onClicked: Weather.erase()
            }
        }
        Row {
            x: 76
            y: 306
            Key { width: 71; letter: "-" }
            Key { width: 426; letter: " " }
        }
    }
}
