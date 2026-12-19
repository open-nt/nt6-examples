// MIT License - see LICENSE
//
// The traffic light of trafficlight.scxml, read at run time by Nt SCXML. The lamps arrive as events sent with
// <send type="qt:signal">; the program prints them, checks that the machine switched itself off and quits.
#include <QCoreApplication>
#include <QScxmlStateMachine>
#include <QTimer>

#include <cstdio>

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    const QString file = argc > 1 ? QString::fromLocal8Bit(argv[1]) : QStringLiteral(TRAFFICLIGHT_SCXML);
    QScxmlStateMachine *machine = QScxmlStateMachine::fromFile(file);
    machine->setParent(&app);
    if (!machine->parseErrors().isEmpty()) {
        for (const QScxmlError &error : machine->parseErrors())
            std::printf("%s\n", qPrintable(error.toString()));
        return 1;
    }
    int lampEvents = 0;
    machine->connectToEvent(QStringLiteral("lamps"), [&lampEvents](const QScxmlEvent &event) {
        ++lampEvents;
        std::printf("%s\n", qPrintable(event.data().toMap().value(QStringLiteral("shown")).toString()));
    });
    machine->connectToState(QStringLiteral("red"), [](bool active) {
        if (active)
            std::printf("(red is active)\n");
    });
    QObject::connect(machine, &QScxmlStateMachine::log, [](const QString &label, const QString &message) {
        std::printf("%s: %s\n", qPrintable(label), qPrintable(message));
    });
    QObject::connect(machine, &QScxmlStateMachine::finished, &app, [&] {
        // Three full cycles and the red that switches the light off.
        QCoreApplication::exit(lampEvents == 10 ? 0 : 1);
    });
    QTimer::singleShot(5000, &app, [] {
        std::printf("FAIL: the light did not finish\n");
        QCoreApplication::exit(1);
    });
    machine->start();
    return app.exec();
}
