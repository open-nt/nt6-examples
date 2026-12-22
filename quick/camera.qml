import QtQuick
import QtQuick.Controls
import QtMultimedia

// A viewfinder: the default camera in a VideoOutput, with buttons to take a picture, mirror and turn the picture and
// change how it fills the window. The last picture shows in the corner.
Rectangle {
    id: root
    width: 720; height: 420; color: "#101830"

    MediaDevices { id: devices }
    readonly property bool hasCamera: devices.videoInputs.length > 0

    CaptureSession {
        camera: Camera { id: camera; cameraDevice: devices.defaultVideoInput; active: root.hasCamera }
        imageCapture: ImageCapture { id: capture }
        videoOutput: video
    }

    VideoOutput {
        id: video
        anchors { left: parent.left; right: panel.left; top: parent.top; bottom: parent.bottom; margins: 12 }
        fillMode: VideoOutput.PreserveAspectFit
    }

    Text {
        anchors.centerIn: video
        visible: !root.hasCamera || camera.error !== Camera.NoError
        color: "#c0c8e0"; font.pixelSize: 18
        text: root.hasCamera ? camera.errorString : "No camera found"
    }

    Column {
        id: panel
        anchors { right: parent.right; top: parent.top; margins: 12 }
        width: 180; spacing: 8

        Text {
            width: parent.width; elide: Text.ElideRight; color: "white"; font.bold: true
            text: root.hasCamera ? devices.defaultVideoInput.description : "No camera"
        }
        Button {
            width: parent.width; text: "Take a picture"
            enabled: capture.readyForCapture
            onClicked: capture.capture()
        }
        Button {
            width: parent.width; text: video.mirrored ? "Unmirror" : "Mirror"
            onClicked: video.mirrored = !video.mirrored
        }
        Button {
            width: parent.width; text: "Turn " + video.orientation + "°"
            onClicked: video.orientation = (video.orientation + 90) % 360
        }
        Button {
            width: parent.width
            text: video.fillMode === VideoOutput.PreserveAspectFit ? "Fit" : "Crop"
            onClicked: video.fillMode = video.fillMode === VideoOutput.PreserveAspectFit
                       ? VideoOutput.PreserveAspectCrop : VideoOutput.PreserveAspectFit
        }
        Rectangle {
            width: parent.width; height: 135; color: "#1c2848"; radius: 4
            Image { anchors.fill: parent; anchors.margins: 4; fillMode: Image.PreserveAspectFit; source: capture.preview }
            Text {
                anchors.centerIn: parent; visible: capture.preview === ""
                color: "#8090b0"; text: "The last picture shows here"
            }
        }
    }
}
