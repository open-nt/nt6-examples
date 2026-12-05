// MIT License - see LICENSE
/*!
    \page hello.html
    \title Hello
    \brief The smallest Nt program: a QCoreApplication, a timer and a signal.

    A counter that is a QObject with one signal, valueChanged(), counts up on a QTimer and prints each value; the
    program quits after a few ticks. It also shows the command line options of QCommandLineParser and the logging
    categories of QLoggingCategory:

    \badcode
    hello                      three ticks, 100 ms apart
    hello --count 5 -i 250     five ticks, 250 ms apart
    hello --debug              also the debug messages of the "hello" category
    hello --help
    \endcode

    The signal has a body here, written by hand with \c{emitSignal()}, so the program needs no moc; the \l{Moc}
    and \l{Signals and Slots} examples let ntmoc write it. \c{hello/} is also a CMake project of its own:
    \c{cmake -S hello -B build-hello}.

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target hello
    build/hello
    \endcode

    \section1 Classes used

    QCommandLineOption, QCommandLineParser, QCoreApplication, QLoggingCategory, QObject, QTimer.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/hello/hello.cpp}{hello/hello.cpp}
*/
#include <QCommandLineOption>
#include <QCommandLineParser>
#include <QCoreApplication>
#include <QLoggingCategory>
#include <QObject>
#include <QTimer>

#include <iostream>

Q_DECLARE_LOGGING_CATEGORY(lcHello)
Q_LOGGING_CATEGORY(lcHello, "hello")

class Counter : public QObject {
    Q_OBJECT
public:
    explicit Counter(QObject *parent = nullptr) : QObject(parent) {}

    void setValue(int v) {
        if (v == m_value)
            return;
        m_value = v;
        emit valueChanged(v);
    }

signals:
    void valueChanged(int value) { emitSignal(&Counter::valueChanged, value); }

private:
    int m_value = 0;
};

// Parses a positive integer option, reporting a bad value through the log.
static bool positiveValue(const QCommandLineParser &parser, const QString &name, int &out) {
    bool ok = false;
    const int v = parser.value(name).toInt(&ok);
    if (!ok || v <= 0) {
        qCWarning(lcHello, "invalid value \"%s\" for --%s", qUtf8Printable(parser.value(name)), qUtf8Printable(name));
        return false;
    }
    out = v;
    return true;
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    QCoreApplication::setApplicationName("hello");
    QCoreApplication::setApplicationVersion("1.0");

    QCommandLineParser parser;
    parser.setApplicationDescription("Counts up on a timer and prints each value.");
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addOptions({
        {{"c", "count"}, "Stop after <n> ticks (default 3).", "n", "3"},
        {{"i", "interval"}, "Time between ticks in milliseconds (default 100).", "ms", "100"},
        {{"d", "debug"}, "Enable debug logging."},
    });
    parser.process(app);

    QLoggingCategory::setFilterRules(parser.isSet("debug") ? "hello.debug=true" : "hello.debug=false");

    int count = 0;
    int interval = 0;
    if (!positiveValue(parser, "count", count) || !positiveValue(parser, "interval", interval))
        return 2;
    qCInfo(lcHello) << "starting:" << count << "ticks every" << interval << "ms";

    Counter counter;
    QObject::connect(&counter, &Counter::valueChanged, [](int v) {
        qCDebug(lcHello) << "valueChanged" << v;
        std::cout << "value = " << v << "\n";
    });

    int ticks = 0;
    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&] {
        counter.setValue(++ticks);
        if (ticks == count) {
            qCInfo(lcHello) << "done";
            QCoreApplication::quit();
        }
    });
    timer.start(interval);

    return app.exec();
}
