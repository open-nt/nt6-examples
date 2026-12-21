import QtQuick
import QtQuick.Particles

Rectangle {
    property int settle: 2500
    width: 360; height: 320; color: "#101830"
    ParticleSystem {
        anchors.fill: parent
        ImageParticle {
            groups: ["stars"]
            anchors.fill: parent
            source: "qrc:///particleresources/star.png"
            color: "#8fb8ff"; colorVariation: 0.4; rotationVariation: 180
        }
        Emitter {
            group: "stars"
            anchors.centerIn: parent; width: 10; height: 10
            emitRate: 90; lifeSpan: 2200; size: 40; sizeVariation: 16; endSize: 8
            velocity: AngleDirection { angleVariation: 180; magnitude: 90; magnitudeVariation: 30 }
        }
        Gravity { anchors.fill: parent; magnitude: 60; angle: 90 }
    }
}
