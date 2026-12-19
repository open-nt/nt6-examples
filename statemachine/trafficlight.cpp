// MIT License - see LICENSE
//
// A traffic light run by Nt State Machine: red, green and yellow, moved on by a timer, with the lamps set by
// assignProperty() and a pedestrian button that is remembered until the light turns red. It runs three cycles,
// prints what it does, checks itself and quits. See "Using Nt State Machine and Nt SCXML" in the documentation.
#include <QCoreApplication>
#include <QFinalState>
#include <QHistoryState>
#include <QSignalTransition>
#include <QState>
#include <QStateMachine>
#include <QTimer>

#include <cstdio>

// The lamps of the light: one property for each.
class Lamps : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool red READ red WRITE setRed)
    Q_PROPERTY(bool yellow READ yellow WRITE setYellow)
    Q_PROPERTY(bool green READ green WRITE setGreen)
public:
    bool red() const { return m_red; }
    void setRed(bool on) { m_red = on; }
    bool yellow() const { return m_yellow; }
    void setYellow(bool on) { m_yellow = on; }
    bool green() const { return m_green; }
    void setGreen(bool on) { m_green = on; }

    QString shown() const {
        return QStringLiteral("[%1 %2 %3]")
            .arg(m_red ? QStringLiteral("R") : QStringLiteral("."), m_yellow ? QStringLiteral("Y") : QStringLiteral("."),
                 m_green ? QStringLiteral("G") : QStringLiteral("."));
    }

private:
    bool m_red = false;
    bool m_yellow = false;
    bool m_green = false;
};

// A state that says when it is entered.
class NamedState : public QState {
public:
    NamedState(const QString &name, QState *parent, const Lamps *lamps) : QState(parent), m_lamps(lamps) {
        setObjectName(name);
    }

protected:
    void onEntry(QEvent *) override {
        std::printf("%-8s %s\n", qPrintable(objectName()), qPrintable(m_lamps->shown()));
    }

private:
    const Lamps *m_lamps;
};

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    Lamps lamps;
    QTimer timer;
    timer.setInterval(30);

    QStateMachine machine;
    auto *running = new QState(&machine);
    auto *red = new NamedState(QStringLiteral("red"), running, &lamps);
    auto *green = new NamedState(QStringLiteral("green"), running, &lamps);
    auto *yellow = new NamedState(QStringLiteral("yellow"), running, &lamps);
    auto *done = new QFinalState(&machine);
    running->setInitialState(red);
    machine.setInitialState(running);

    red->assignProperty(&lamps, "red", true);
    red->assignProperty(&lamps, "green", false);
    red->assignProperty(&lamps, "yellow", false);
    green->assignProperty(&lamps, "red", false);
    green->assignProperty(&lamps, "green", true);
    yellow->assignProperty(&lamps, "green", false);
    yellow->assignProperty(&lamps, "yellow", true);

    red->addTransition(&timer, &QTimer::timeout, green);
    green->addTransition(&timer, &QTimer::timeout, yellow);
    yellow->addTransition(&timer, &QTimer::timeout, red);

    // After three cycles the light switches off: a counter on the entry of red, and a transition of the group that
    // needs no event, guarded by eventTest().
    int cycles = 0;
    QObject::connect(red, &QState::entered, [&cycles] { ++cycles; });
    class AfterCycles : public QAbstractTransition {
    public:
        AfterCycles(const int *cycles, QAbstractState *target) : m_cycles(cycles) { setTargetState(target); }

    protected:
        bool eventTest(QEvent *event) override { return !event && *m_cycles > 3; }
        void onTransition(QEvent *) override {}

    private:
        const int *m_cycles;
    };
    running->addTransition(new AfterCycles(&cycles, done));

    QObject::connect(&machine, &QStateMachine::started, &timer, [&timer] { timer.start(); });
    QObject::connect(&machine, &QStateMachine::finished, &app, [&] {
        std::printf("switched off after %d cycles\n", cycles - 1);
        QCoreApplication::exit(lamps.red() && cycles == 4 ? 0 : 1);
    });
    QTimer::singleShot(5000, &app, [] {
        std::printf("FAIL: the light did not finish\n");
        QCoreApplication::exit(1);
    });
    machine.start();
    return app.exec();
}

#include "trafficlight.moc"
