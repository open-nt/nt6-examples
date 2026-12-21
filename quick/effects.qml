import QtQuick
import QtQuick.Controls
import QtQuick.Effects
import QtQuick.Layouts
import QtQuick.Particles
import QtQuick.Timeline

Rectangle {
    width: 720; height: 420; color: "#101830"

    ParticleSystem {
        id: fountain
        width: 360; height: parent.height
        ImageParticle {
            anchors.fill: parent
            source: "qrc:///particleresources/glowdot.png"
            color: "#60a0ff"; colorVariation: 0.3
        }
        Emitter {
            x: 170; y: 380; width: 20; height: 10
            emitRate: 200; lifeSpan: 2400; size: 22; endSize: 6
            velocity: AngleDirection { angle: 270; angleVariation: 12; magnitude: 260; magnitudeVariation: 30 }
            acceleration: PointDirection { y: 170 }
        }
    }

    // The badge goes from left to right and back, and changes colour on the way.
    Rectangle { id: badge; x: 380; y: 24; width: 40; height: 40; radius: 8; color: "steelblue" }
    Timeline {
        startFrame: 0; endFrame: 1000; enabled: true
        animations: TimelineAnimation { duration: 2500; running: true; loops: Animation.Infinite; pingPong: true }
        KeyframeGroup {
            target: badge; property: "x"
            Keyframe { frame: 0; value: 380 }
            Keyframe { frame: 1000; value: 660; easing.type: Easing.InOutQuad }
        }
        KeyframeGroup {
            target: badge; property: "color"
            Keyframe { frame: 0; value: "steelblue" }
            Keyframe { frame: 1000; value: "orange" }
        }
    }

    Rectangle {
        id: card
        x: 480; y: 100; width: 120; height: 120; radius: 20
        visible: false
        gradient: Gradient {
            GradientStop { position: 0; color: "#ffb347" }
            GradientStop { position: 1; color: "#d6453d" }
        }
        Text { anchors.centerIn: parent; text: "Nt"; font.pixelSize: 52; font.bold: true; color: "white" }
    }
    MultiEffect {
        source: card
        anchors.fill: card
        shadowEnabled: true; shadowBlur: 0.8; shadowVerticalOffset: shadow.value; shadowColor: "black"
        blurEnabled: blur.value > 0; blur: blur.value
        saturation: saturation.value
    }

    Pane {
        x: 380; y: 260; width: 320
        GridLayout {
            anchors.fill: parent
            columns: 2
            Label { text: "Shadow" }
            Slider { id: shadow; Layout.fillWidth: true; to: 20; value: 10 }
            Label { text: "Blur" }
            Slider { id: blur; Layout.fillWidth: true }
            Label { text: "Saturation" }
            Slider { id: saturation; Layout.fillWidth: true; from: -1; to: 1; value: 0 }
        }
    }
}
