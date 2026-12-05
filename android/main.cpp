// MIT License - see LICENSE
/*!
    \page android-hello.html
    \title Hello Android
    \brief A Qt 6 application with no Android-specific code.

    A Qt 6 application with no Android-specific code: a counter, a text field and a list. The same source runs on
    the desktop and, built with Nt, on an Android device.

    \section1 Building and running

    The target \c{qt_hello} of \c{android/}, a Qt 6 project that builds for the desktop with Qt or Nt, and for Android with Nt into an APK; see \l{Android examples}.

    \section1 Classes used

    QApplication, QClipboard, QFont, QHBoxLayout, QLabel, QLineEdit, QListWidget, QObject, QPushButton, QVBoxLayout,
    QWidget.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/android/main.cpp}{android/main.cpp}
*/
#include <QApplication>
#include <QClipboard>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle(QStringLiteral("Hello from Nt"));
    auto *layout = new QVBoxLayout(&window);

    auto *title = new QLabel(QStringLiteral("Qt 6 on Android, with Nt"));
    QFont font = title->font();
    font.setPointSize(font.pointSize() + 6);
    title->setFont(font);
    layout->addWidget(title);

    auto *counter = new QLabel(QStringLiteral("Taps: 0"));
    layout->addWidget(counter);
    auto *button = new QPushButton(QStringLiteral("Tap me"));
    button->setMinimumHeight(96);
    layout->addWidget(button);
    int taps = 0;
    QObject::connect(button, &QPushButton::clicked, [&] { counter->setText(QStringLiteral("Taps: %1").arg(++taps)); });

    auto *edit = new QLineEdit;
    edit->setPlaceholderText(QStringLiteral("Type a note and press Enter"));
    layout->addWidget(edit);
    auto *row = new QHBoxLayout;
    auto *copy = new QPushButton(QStringLiteral("Copy"));
    auto *paste = new QPushButton(QStringLiteral("Paste"));
    row->addWidget(copy);
    row->addWidget(paste);
    layout->addLayout(row);
    QObject::connect(copy, &QPushButton::clicked, [&] { QApplication::clipboard()->setText(edit->text()); });
    QObject::connect(paste, &QPushButton::clicked, [&] { edit->insert(QApplication::clipboard()->text()); });
    auto *notes = new QListWidget;
    layout->addWidget(notes, 1);
    QObject::connect(edit, &QLineEdit::returnPressed, [&] {
        if (!edit->text().isEmpty())
            notes->addItem(edit->text());
        edit->clear();
    });

    window.show();
    return app.exec();
}
