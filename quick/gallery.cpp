// MIT License - see LICENSE
/*!
    \page quick-gallery.html
    \title Quick Gallery
    \brief The controls of Qt Quick Controls in one window.

    Buttons, switches, ranges, fields, a list and a dialog of QtQuick.Controls, laid out with QtQuick.Layouts on the
    pages of a TabBar and a StackLayout.

    \badcode
    quick_gallery                      shows the window
    quick_gallery -platform offscreen --grab out.png    writes a picture of it, without a display
    \endcode

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target quick_gallery
    build/quick/quick_gallery
    \endcode

    \section1 Classes used

    QGuiApplication, QImage, QQuickView, QTimer, QUrl.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/quick/gallery.cpp}{quick/gallery.cpp} and
    \l{https://github.com/open-nt/nt6-examples/blob/main/quick/gallery.qml}{quick/gallery.qml}
*/
#include "show.h"

int main(int argc, char **argv) {
    return showDocument(argc, argv, QStringLiteral("gallery"), QStringLiteral("Quick Gallery"));
}
