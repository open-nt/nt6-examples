// MIT License - see LICENSE
/*!
    \page quick-graphs.html
    \title Quick Graphs
    \brief Live graphs in QML with QtGraphs.

    A line graph that a Timer feeds, bars that follow it, and a donut, drawn by GraphsView in a light or a dark colour
    scheme that a switch changes.

    \badcode
    quick_graphs                      shows the window
    quick_graphs -platform offscreen --grab out.png    writes a picture of it, without a display
    \endcode

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target quick_graphs
    build/quick/quick_graphs
    \endcode

    \section1 Classes used

    QGuiApplication, QImage, QQuickView, QTimer, QUrl.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/quick/graphs.cpp}{quick/graphs.cpp} and
    \l{https://github.com/open-nt/nt6-examples/blob/main/quick/graphs.qml}{quick/graphs.qml}
*/
#include "show.h"

int main(int argc, char **argv) {
    return showDocument(argc, argv, QStringLiteral("graphs"), QStringLiteral("Quick Graphs"));
}
