// MIT License - see LICENSE
import QtQuick 2.15

Item {
    id: page
    property color ink: Weather.day ? "#16283a" : "#eaf1f8"
    property color muted: Weather.day ? "#5a6e81" : "#8da0b5"
    property color track: Weather.day ? "#d3dde7" : "#24344a"

    // The sky, whose color follows the weather and the hour.
    Rectangle {
        id: header
        width: 720
        height: 588
        color: Weather.sky === 0 ? "#2873c4" : Weather.sky === 1 ? "#547591"
             : Weather.sky === 2 ? "#3b5b74" : Weather.sky === 3 ? "#3f4468"
             : Weather.sky === 4 ? "#1b2d55" : "#587489"

        // The location; touch it to change it.
        Rectangle {
            x: 24
            y: 24
            width: Math.min(490, placeName.width + 92)
            height: 76
            radius: 38
            color: placeTouch.pressed ? "#40ffffff" : "#20ffffff"

            Image {
                x: 18
                y: 18
                source: "pin-40.png"
            }
            Text {
                id: placeName
                x: 64
                anchors.verticalCenter: parent.verticalCenter
                text: Weather.place
                color: "white"
                font.pixelSize: 38
                font.bold: true
            }
            MouseArea {
                id: placeTouch
                anchors.fill: parent
                onClicked: Weather.openPlaces()
            }
        }

        // When the forecast is from; touch it to ask again.
        Text {
            anchors.right: parent.right
            anchors.rightMargin: 40
            y: 46
            text: Weather.busy ? "Updating…" : Weather.offline ? "No network" : Weather.updated
            color: Weather.offline ? "#ffd27a" : "#d9ffffff"
            font.pixelSize: 26
        }
        MouseArea {
            x: 540
            y: 16
            width: 180
            height: 92
            onClicked: Weather.refresh()
        }

        Item {
            width: 720
            height: 588
            visible: Weather.ready

            Text {
                x: 40
                y: 124
                text: Weather.date
                color: "#d9ffffff"
                font.pixelSize: 26
            }
            Text {
                x: 32
                y: 140
                text: Weather.temperature + "°"
                color: "white"
                font.pixelSize: 184
            }
            Image {
                x: 436
                y: 142
                width: 240
                height: 240
                source: Weather.icon === "" ? "" : Weather.icon + "-240.png"
            }
            Text {
                x: 40
                y: 374
                text: Weather.condition
                color: "white"
                font.pixelSize: 38
                font.bold: true
            }
            Text {
                x: 40
                y: 424
                text: "Feels like " + Weather.feelsLike + "°"
                color: "#d9ffffff"
                font.pixelSize: 26
            }

            Row {
                x: 40
                y: 484
                Stat { label: "Rain"; reading: Weather.rain + "%" }
                Stat { label: "Wind km/h"; reading: Weather.wind + " " + Weather.windFrom }
                Stat { label: "Humidity"; reading: Weather.humidity + "%" }
                Stat { label: "UV"; reading: "" + Weather.uv }
            }
        }

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            y: 280
            visible: !Weather.ready
            text: Weather.offline ? "Waiting for the network" : "Getting the forecast"
            color: "white"
            font.pixelSize: 38
            font.bold: true
        }
    }

    // The week's hours: each temperature stands on a column as high as it is warm. Drag them sideways to look ahead; a
    // flick carries on, and they come to rest on a whole column. Part of the next column shows that there is more.
    HourModel { id: hourModel }
    Item {
        id: hours
        property real columnWidth: 82
        property real offset: 0 // how far they are scrolled
        property real rest: 0   // where they come to rest
        property real end: Math.max(0, hourColumns.count * columnWidth + 64 - width)
        property bool ready: Weather.ready
        // How many days after today the hour in the middle of the screen is.
        property int daysAhead: Math.floor((Weather.firstHour
                                            + Math.floor((Math.min(offset, end) + width / 2 - 32) / columnWidth)) / 24)
        y: 608
        width: 720
        height: 262
        clip: true
        visible: Weather.ready
        // Another place starts from now.
        onReadyChanged: {
            if (!ready) {
                glide.stop()
                offset = 0
            }
        }

        function bounded(position: real) : real {
            return Math.max(0, Math.min(end, position))
        }

        Row {
            x: 32 - Math.min(hours.offset, hours.end)
            Repeater {
                id: hourColumns
                model: hourModel
                Item {
                    width: hours.columnWidth
                    height: 262
                    // Where a day begins.
                    Rectangle {
                        width: 2
                        height: 262
                        color: page.track
                        visible: model.newDay
                    }
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: model.label
                        color: model.now || model.newDay ? page.ink : page.muted
                        font.pixelSize: 26
                    }
                    Image {
                        x: 15
                        y: 40
                        source: model.icon + "-52.png"
                    }
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        y: 150 - model.level * 46
                        text: model.temperature + "°"
                        color: page.ink
                        font.pixelSize: 26
                        font.bold: true
                    }
                    Rectangle {
                        x: 21
                        y: 190 - model.level * 46
                        width: 40
                        height: 72 + model.level * 46
                        radius: 8
                        color: model.temperature < 8 ? "#4f9be0" : model.temperature < 16 ? "#3fb5a3"
                             : model.temperature < 24 ? "#e9b32f" : model.temperature < 31 ? "#ee8a35" : "#dd4f2c"
                    }
                }
            }
        }

        // Says so when the hours have been dragged past today.
        Rectangle {
            anchors.right: parent.right
            anchors.rightMargin: 16
            width: aheadText.width + 32
            height: 36
            radius: 18
            color: page.ink
            visible: hours.daysAhead > 0
            Text {
                id: aheadText
                anchors.centerIn: parent
                text: "+" + hours.daysAhead + (hours.daysAhead === 1 ? " day" : " days")
                color: Weather.day ? "#eef3f8" : "#0d1626"
                font.pixelSize: 22
                font.bold: true
            }
        }

        MouseArea {
            id: drag
            property real grabbed: 0 // the offset under the finger, from the left edge
            property real sampled: 0
            property real speed: 0   // pixels in each interval of the sampler
            anchors.fill: parent
            onPressed: {
                glide.stop()
                grabbed = hours.offset + mouse.x
                sampled = mouse.x
                speed = 0
            }
            onPositionChanged: hours.offset = hours.bounded(grabbed - mouse.x)
            onReleased: settle()
            onCanceled: settle()

            function settle() {
                hours.rest = hours.bounded(Math.round((hours.offset + speed * 10) / hours.columnWidth) * hours.columnWidth)
                glide.start()
            }
        }
        // Touches carry no time, so the speed of the finger is sampled.
        Timer {
            interval: 30
            repeat: true
            running: drag.pressed
            onTriggered: {
                drag.speed = (drag.speed + drag.sampled - drag.mouseX) / 2
                drag.sampled = drag.mouseX
            }
        }
        NumberAnimation {
            id: glide
            target: hours
            property: "offset"
            to: hours.rest
            duration: 500
            easing.type: Easing.OutCubic
        }
    }

    Rectangle {
        x: 40
        y: 884
        width: 640
        height: 2
        color: page.track
        visible: Weather.ready
    }

    // The week: where each day's temperatures lie among all of them.
    DayModel { id: dayModel }
    Column {
        x: 40
        y: 896
        visible: Weather.ready
        Repeater {
            model: dayModel
            Item {
                width: 640
                height: 53
                Text {
                    y: 9
                    text: model.label
                    color: page.ink
                    font.pixelSize: 26
                }
                Image {
                    x: 104
                    source: model.icon + "-52.png"
                }
                Text {
                    x: 164
                    y: 9
                    width: 76
                    text: model.rain + "%"
                    color: Weather.day ? "#1f6fb5" : "#7cc0f2"
                    font.pixelSize: 26
                    horizontalAlignment: Text.AlignRight
                }
                Text {
                    x: 250
                    y: 9
                    width: 64
                    text: model.low + "°"
                    color: page.muted
                    font.pixelSize: 26
                    horizontalAlignment: Text.AlignRight
                }
                Rectangle {
                    x: 334
                    y: 22
                    width: 230
                    height: 10
                    radius: 5
                    color: page.track
                    Rectangle {
                        x: model.from * 230
                        width: Math.max(10, (model.to - model.from) * 230)
                        height: 10
                        radius: 5
                        color: model.high < 8 ? "#4f9be0" : model.high < 16 ? "#3fb5a3"
                             : model.high < 24 ? "#e9b32f" : model.high < 31 ? "#ee8a35" : "#dd4f2c"
                    }
                }
                Text {
                    x: 576
                    y: 9
                    width: 64
                    text: model.high + "°"
                    color: page.ink
                    font.pixelSize: 26
                    font.bold: true
                    horizontalAlignment: Text.AlignRight
                }
            }
        }
    }
}
