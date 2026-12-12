// MIT License - see LICENSE
#include "notewindow.h"

#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QDateTime>
#include <QEvent>
#include <QListWidget>
#include <QMenu>
#include <QMenuBar>
#include <QStatusBar>
#include <QTranslator>

#include "ui_preferences.h"

NoteWindow::NoteWindow(QWidget *parent)
    : QMainWindow(parent), m_translator(new QTranslator(this)), m_list(new QListWidget(this)) {
    setCentralWidget(m_list);

    m_fileMenu = menuBar()->addMenu(QString());
    m_newAction = m_fileMenu->addAction(QString(), QKeySequence::New, this, &NoteWindow::addNote);
    m_deleteAction = m_fileMenu->addAction(QString(), QKeySequence::Delete, this, &NoteWindow::deleteNote);
    m_preferencesAction = m_fileMenu->addAction(QString(), this, &NoteWindow::showPreferences);
    m_fileMenu->addSeparator();
    m_quitAction = m_fileMenu->addAction(QString(), QKeySequence::Quit, this, &QWidget::close);

    // The names of the languages are written in their own language, so they are not translated.
    m_languageMenu = menuBar()->addMenu(QString());
    m_languages = new QActionGroup(this);
    for (const auto &[code, name] : {std::pair{"en", "English"}, {"de", "Deutsch"}, {"fr", "Français"}}) {
        QAction *action = m_languageMenu->addAction(QString::fromUtf8(name));
        action->setCheckable(true);
        action->setData(QString::fromLatin1(code));
        m_languages->addAction(action);
    }
    m_languages->actions().constFirst()->setChecked(true);
    connect(m_languages, &QActionGroup::triggered, this,
            [this](QAction *action) { setLanguage(action->data().toString()); });

    retranslate();
    resize(480, 320);
}

bool NoteWindow::setLanguage(const QString &language) {
    QCoreApplication::removeTranslator(m_translator);
    bool loaded = true;
    if (!language.isEmpty() && language != QLatin1String("en"))
        loaded = m_translator->load(QStringLiteral(":/i18n/notes_%1.qm").arg(language));
    else
        loaded = m_translator->load(QStringLiteral(":/i18n/notes_en.qm")); // the plural forms of English
    if (loaded)
        QCoreApplication::installTranslator(m_translator);
    for (QAction *action : m_languages->actions())
        action->setChecked(action->data().toString() == (language.isEmpty() ? QStringLiteral("en") : language));
    // Installing or removing a translator sends QEvent::LanguageChange to every widget: see changeEvent().
    return loaded;
}

void NoteWindow::changeEvent(QEvent *event) {
    if (event->type() == QEvent::LanguageChange)
        retranslate();
    QMainWindow::changeEvent(event);
}

void NoteWindow::retranslate() {
    setWindowTitle(tr("Notes"));
    m_fileMenu->setTitle(tr("&File"));
    m_newAction->setText(tr("&New Note"));
    m_deleteAction->setText(tr("&Delete Note"));
    m_preferencesAction->setText(tr("&Preferences..."));
    m_quitAction->setText(tr("&Quit"));
    //: The menu that lists the languages of the program
    m_languageMenu->setTitle(tr("&Language"));
    updateStatus();
}

void NoteWindow::addNote() {
    //: %1 is the date and time the note was written
    m_list->addItem(tr("Note of %1").arg(QLocale().toString(QDateTime::currentDateTime(), QLocale::ShortFormat)));
    updateStatus();
}

void NoteWindow::deleteNote() {
    delete m_list->currentItem();
    updateStatus();
}

void NoteWindow::showPreferences() {
    QDialog dialog(this);
    Ui::Preferences ui;
    // The texts of the form are translated by setupUi() too: ntlupdate reads preferences.ui, and the generated
    // retranslateUi() calls QCoreApplication::translate("Preferences", ...).
    ui.setupUi(&dialog);
    dialog.exec();
}

void NoteWindow::updateStatus() {
    // %n picks the plural form of the language: "1 note", "2 notes"; Polish, for one, has three forms.
    statusBar()->showMessage(tr("%n note(s)", nullptr, static_cast<int>(m_list->count())));
}

QString NoteWindow::statusText() const { return statusBar()->currentMessage(); }
