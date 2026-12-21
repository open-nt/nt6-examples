import QtQuick
import QtQuick.Particles

Rectangle {
    property int settle: 2500
    width: 360; height: 320; color: "black"
    ParticleSystem {
        anchors.fill: parent
        ImageParticle {
            anchors.fill: parent
            source: "qrc:///particleresources/glowdot.png"
            color: "#ff9030"; colorVariation: 0.2
        }
        Emitter {
            x: 160; y: 280; width: 40; height: 10
            emitRate: 160; lifeSpan: 1600; size: 28; endSize: 6
            velocity: AngleDirection { angle: 270; angleVariation: 15; magnitude: 120 }
        }
        Turbulence { anchors.fill: parent; strength: 40 }
    }
}
