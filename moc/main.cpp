// MIT License - see LICENSE
/*!
    \page moc.html
    \title Moc
    \brief Signals declared without bodies, written by ntmoc, as in a Qt project with CMAKE_AUTOMOC.

    \c{moc/shape.h} declares a QObject subclass, \c{shapes::Shape}, whose signals have no bodies: one with a
    default argument, overloads, and one that carries a \c{std::string}. \c{nt_enable_automoc()} in CMake runs
    ntmoc on the header, which writes them, the way \c{CMAKE_AUTOMOC} runs moc for Qt. The program connects to the
    signals, overloads included with \c{qOverload}, and changes the shape twice on a timer.

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target moc_example
    build/moc_example
    \endcode

    \section1 Classes used

    QCoreApplication, QObject, QTimer.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/moc/main.cpp}{moc/main.cpp}, \l{https://github.com/open-nt/nt6-examples/blob/main/moc/shape.h}{moc/shape.h}
*/
#include "shape.h"

#include <QCoreApplication>
#include <QTimer>

#include <iostream>

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);

    shapes::Shape shape;
    QObject::connect(&shape, &shapes::Shape::sidesChanged,
                     [](int n) { std::cout << "sides = " << n << "\n"; });
    QObject::connect(&shape, &shapes::Shape::renamed,
                     [](const std::string &name) { std::cout << "name  = " << name << "\n"; });
    QObject::connect(&shape, qOverload<double>(&shapes::Shape::resized),
                     [](double s) { std::cout << "scale = " << s << "\n"; });

    int step = 0;
    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&] {
        shape.setSides(4 + step);
        emit shape.resized(1.5 * (step + 1));
        if (++step == 2)
            QCoreApplication::quit();
    });
    timer.start(50);

    return app.exec();
}
