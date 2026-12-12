// MIT License - see LICENSE
//
// A dialog drawn in ntdesigner (contactdialog.ui) and compiled into the program with ntuic: CMake's AUTOUIC runs
// ntuic for every source that includes "ui_<name>.h". See "Using Nt Designer" in the documentation.
//
//   designer_form            shows the dialog and prints what was entered
//   designer_form --check    fills the form in, accepts it and prints it, without showing it (a test)
#include <QApplication>
#include <QComboBox>
#include <QLineEdit>
#include <QPlainTextEdit>

#include <cstdio>

#include "contactdialog.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    ContactDialog dialog;
    if (QCoreApplication::arguments().contains(QStringLiteral("--check"))) {
        // The widgets of the form keep the object names they were given in ntdesigner.
        dialog.findChild<QLineEdit *>(QStringLiteral("nameEdit"))->setText(QStringLiteral("Ada"));
        dialog.findChild<QLineEdit *>(QStringLiteral("emailEdit"))->setText(QStringLiteral("ada@example.com"));
        dialog.findChild<QComboBox *>(QStringLiteral("topicCombo"))->setCurrentIndex(2);
        dialog.findChild<QPlainTextEdit *>(QStringLiteral("messageEdit"))->setPlainText(QStringLiteral("Dark mode"));
        dialog.accept();
        std::printf("%s\n", qPrintable(dialog.summary()));
        return dialog.result() == QDialog::Accepted ? 0 : 1;
    }
    if (dialog.exec() != QDialog::Accepted)
        return 1;
    std::printf("%s\n", qPrintable(dialog.summary()));
    return 0;
}
