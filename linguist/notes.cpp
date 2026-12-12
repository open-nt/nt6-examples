// MIT License - see LICENSE
//
// A notes window translated with Nt Linguist: the texts are marked with tr(), ntlupdate collects them into
// notes_de.ts and notes_fr.ts, a translator fills these in (with ntlinguist, or Qt's Linguist), and the build
// compiles them with ntlrelease into .qm files embedded under :/i18n. The Language menu switches the language while
// the program runs. See "Using Nt Linguist" in the documentation.
//
//   notes                 in the user's language, if there is a translation of it
//   notes --lang fr       in French
//   notes --check         switches through the languages and prints the texts (a test)
//
// After changing the texts, `cmake --build <build> --target update_translations` updates the TS files.
#include <QApplication>
#include <QLocale>

#include <cstdio>

#include "notewindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    const QStringList args = QCoreApplication::arguments();
    NoteWindow window;

    if (args.contains(QStringLiteral("--check"))) {
        const QStringList expected = {QStringLiteral("Notes"), QStringLiteral("Notizen"), QStringLiteral("Notes")};
        const QStringList status = {QStringLiteral("0 notes"), QStringLiteral("0 Notizen"), QStringLiteral("0 note")};
        int failures = 0;
        const QStringList languages = {QStringLiteral("en"), QStringLiteral("de"), QStringLiteral("fr")};
        for (qsizetype i = 0; i < languages.size(); ++i) {
            if (!window.setLanguage(languages.at(i)))
                ++failures;
            // The widgets hear of the change of language through a posted QEvent::LanguageChange.
            QCoreApplication::processEvents();
            std::printf("%s: %s, %s\n", qPrintable(languages.at(i)), qPrintable(window.windowTitle()),
                        qPrintable(window.statusText()));
            if (window.windowTitle() != expected.at(i) || window.statusText() != status.at(i))
                ++failures;
        }
        return failures == 0 ? 0 : 1;
    }

    const qsizetype lang = args.indexOf(QStringLiteral("--lang"));
    if (lang > 0 && lang + 1 < args.size())
        window.setLanguage(args.at(lang + 1));
    else
        window.setLanguage(QLocale().name().section(QLatin1Char('_'), 0, 0));
    window.show();
    return QApplication::exec();
}
