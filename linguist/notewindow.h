// MIT License - see LICENSE
//
// The window of the notes example. Every text the user sees goes through tr(), so ntlupdate finds it, and is set
// in retranslate(), so a change of language at run time reaches it.
#pragma once

#include <QMainWindow>

class QAction;
class QActionGroup;
class QListWidget;
class QMenu;
class QTranslator;

class NoteWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit NoteWindow(QWidget *parent = nullptr);

    // Installs the translation of the language (de, fr; en or empty for the source texts) from :/i18n.
    bool setLanguage(const QString &language);
    // The status bar's text, for the test.
    QString statusText() const;

protected:
    void changeEvent(QEvent *event) override;

private:
    void retranslate();
    void addNote();
    void deleteNote();
    void showPreferences();
    void updateStatus();

    QTranslator *m_translator;
    QListWidget *m_list;
    QMenu *m_fileMenu;
    QMenu *m_languageMenu;
    QAction *m_newAction;
    QAction *m_deleteAction;
    QAction *m_preferencesAction;
    QAction *m_quitAction;
    QActionGroup *m_languages;
};
