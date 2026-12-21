import QtQuick
import QtQuick.Timeline

Rectangle {
    width: 560; height: 250; color: "white"
    Column {
        anchors.fill: parent; anchors.margins: 12; spacing: 6
        Repeater {
            model: [0, 250, 500, 750, 1000]
            Item {
                required property int modelData
                width: 536; height: 40
                Text { anchors.verticalCenter: parent.verticalCenter; text: "Frame " + modelData; font.pixelSize: 12 }
                Rectangle { x: 90; width: 440; height: 40; color: "#f1f3f5" }
                Item {
                    x: 90; width: 440; height: 40
                    Rectangle {
                        id: badge
                        width: 40; height: 40; radius: 6; color: "steelblue"
                    }
                    Timeline {
                        startFrame: 0; endFrame: 1000; enabled: true; currentFrame: modelData
                        KeyframeGroup {
                            target: badge; property: "x"
                            Keyframe { frame: 0; value: 0 }
                            Keyframe { frame: 1000; value: 400; easing.type: Easing.InOutQuad }
                        }
                        KeyframeGroup {
                            target: badge; property: "color"
                            Keyframe { frame: 0; value: "steelblue" }
                            Keyframe { frame: 1000; value: "orange" }
                        }
                    }
                }
            }
        }
    }
}
