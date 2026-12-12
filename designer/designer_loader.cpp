// MIT License - see LICENSE
//
// The same form, contactdialog.ui, read when the program runs instead of compiled in: QUiLoader (Nt UiTools) builds
// the widgets from the file, here from the program's resources, and the program finds them by their object names.
// A changed form needs no rebuild of the code, but the code only knows the widgets by name.
//
//   designer_loader [file.ui]    shows the form (contactdialog.ui from the resources, or the given file)
//   designer_loader --check      loads it without showing it and lists its widgets (a test)
#include <QApplication>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFile>
#include <QLineEdit>
#include <QUiLoader>

#include <cstdio>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QStringList args = QCoreApplication::arguments().mid(1);
    const bool check = args.removeAll(QStringLiteral("--check")) > 0;

    QFile file(args.isEmpty() ? QStringLiteral(":/forms/contactdialog.ui") : args.first());
    if (!file.open(QIODevice::ReadOnly)) {
        std::fprintf(stderr, "cannot open %s\n", qPrintable(file.fileName()));
        return 1;
    }
    QUiLoader loader;
    QWidget *form = loader.load(&file);
    if (!form) {
        std::fprintf(stderr, "%s\n", qPrintable(loader.errorString()));
        return 1;
    }
    auto *dialog = qobject_cast<QDialog *>(form);
    if (auto *buttons = form->findChild<QDialogButtonBox *>(QStringLiteral("buttonBox")); buttons && dialog)
        QObject::connect(buttons, &QDialogButtonBox::accepted, dialog, &QDialog::accept);

    if (check) {
        for (const QWidget *child : form->findChildren<QWidget *>())
            if (!child->objectName().isEmpty() && !child->objectName().startsWith(QLatin1String("qt_")))
                std::printf("%s %s\n", child->metaObject()->className(), qPrintable(child->objectName()));
        const bool ok = dialog && form->findChild<QLineEdit *>(QStringLiteral("nameEdit"));
        delete form;
        return ok ? 0 : 1;
    }
    if (dialog) {
        const int result = dialog->exec();
        if (result == QDialog::Accepted)
            std::printf("name: %s\n", qPrintable(form->findChild<QLineEdit *>(QStringLiteral("nameEdit"))->text()));
        delete form;
        return result == QDialog::Accepted ? 0 : 1;
    }
    form->show();
    const int code = QApplication::exec();
    delete form;
    return code;
}
