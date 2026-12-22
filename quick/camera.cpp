// MIT License - see LICENSE
/*!
    \page quick-camera.html
    \title Quick Camera
    \brief A viewfinder in QML: Camera, CaptureSession, VideoOutput and ImageCapture of the QtMultimedia module.

    The default camera shows in a VideoOutput. Buttons take a picture with ImageCapture, whose preview shows in an
    Image, mirror the picture, turn it a quarter at a time and switch between fitting and cropping it. Without a
    camera the window says so.

    The program links \c Nt6::Multimedia and \c Nt6::Quick, as a Qt program links \c Qt6::Multimedia and
    \c Qt6::Quick: the QtMultimedia QML module comes with them.

    \badcode
    quick_camera                      shows the window
    quick_camera -platform offscreen --grab out.png    writes a picture of it, without a display
    \endcode

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target quick_camera
    build/quick/quick_camera
    \endcode

    \section1 Classes used

    QGuiApplication, QImage, QQuickView, QTimer, QUrl.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/quick/camera.cpp}{quick/camera.cpp} and
    \l{https://github.com/open-nt/nt6-examples/blob/main/quick/camera.qml}{quick/camera.qml}
*/
#include "show.h"

int main(int argc, char **argv) {
    return showDocument(argc, argv, QStringLiteral("camera"), QStringLiteral("Quick Camera"));
}
