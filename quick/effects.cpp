// MIT License - see LICENSE
/*!
    \page quick-effects.html
    \title Quick Effects
    \brief Particles, a timeline and image effects in QML.

    A particle fountain of QtQuick.Particles, a badge moved by the keyframes of QtQuick.Timeline, and a card whose
    shadow, blur and saturation come from the MultiEffect of QtQuick.Effects and follow three sliders.

    \badcode
    quick_effects                      shows the window
    quick_effects -platform offscreen --grab out.png    writes a picture of it, without a display
    \endcode

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target quick_effects
    build/quick/quick_effects
    \endcode

    \section1 Classes used

    QGuiApplication, QImage, QQuickView, QTimer, QUrl.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/quick/effects.cpp}{quick/effects.cpp} and
    \l{https://github.com/open-nt/nt6-examples/blob/main/quick/effects.qml}{quick/effects.qml}
*/
#include "show.h"

int main(int argc, char **argv) {
    return showDocument(argc, argv, QStringLiteral("effects"), QStringLiteral("Quick Effects"));
}
