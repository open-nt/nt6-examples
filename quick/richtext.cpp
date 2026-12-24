// MIT License - see LICENSE
/*!
    \page quick-richtext.html
    \title Quick Rich Text
    \brief A mission log edited as rich text in a QML TextEdit, formatted from C++ with QTextCursor.

    A TextEdit holds the log as rich text. The buttons above it call a small C++ object, LogFormatter, which takes
    the QTextDocument of the editor from its \c textDocument and changes the selected text with a QTextCursor:
    bold, italic and underlined text, bulleted items and a table of waypoints. Undo and redo come from the editor.

    \badcode
    quick_richtext                      shows the window
    quick_richtext -platform offscreen --grab out.png    writes a picture of it, without a display
    \endcode

    \section1 Building and running

    The examples are built together against an installed Nt (see \l{Building the examples}):

    \badcode
    cmake --build build --target quick_richtext
    build/quick/quick_richtext
    \endcode

    \section1 Classes used

    QGuiApplication, QQuickTextDocument, QQuickView, QTextCharFormat, QTextCursor, QTextDocument, QTextList,
    QTextTable.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/quick/richtext.cpp}{quick/richtext.cpp} and
    \l{https://github.com/open-nt/nt6-examples/blob/main/quick/richtext.qml}{quick/richtext.qml}
*/
#include "show.h"

#include <QtGui/QTextCharFormat>
#include <QtGui/QTextCursor>
#include <QtGui/QTextDocument>
#include <QtGui/QTextList>
#include <QtGui/QTextTable>
#include <QtQml/qqml.h>
#include <QtQuick/QQuickTextDocument>

// Formats the selection of a TextEdit: QML gives it the editor's textDocument and selection.
class LogFormatter : public QObject {
    Q_OBJECT
    Q_PROPERTY(QQuickTextDocument *document READ document WRITE setDocument NOTIFY documentChanged)
    Q_PROPERTY(int selectionStart READ selectionStart WRITE setSelectionStart NOTIFY selectionChanged)
    Q_PROPERTY(int selectionEnd READ selectionEnd WRITE setSelectionEnd NOTIFY selectionChanged)

public:
    QQuickTextDocument *document() const { return m_document; }
    void setDocument(QQuickTextDocument *document) {
        m_document = document;
        emit documentChanged();
    }
    int selectionStart() const { return m_start; }
    void setSelectionStart(int start) {
        m_start = start;
        emit selectionChanged();
    }
    int selectionEnd() const { return m_end; }
    void setSelectionEnd(int end) {
        m_end = end;
        emit selectionChanged();
    }

    Q_INVOKABLE void toggleBold() {
        QTextCursor c = cursor();
        QTextCharFormat format;
        format.setFontWeight(c.charFormat().fontWeight() >= QFont::Bold ? QFont::Normal : QFont::Bold);
        c.mergeCharFormat(format);
    }
    Q_INVOKABLE void toggleItalic() {
        QTextCursor c = cursor();
        QTextCharFormat format;
        format.setFontItalic(!c.charFormat().fontItalic());
        c.mergeCharFormat(format);
    }
    Q_INVOKABLE void toggleUnderline() {
        QTextCursor c = cursor();
        QTextCharFormat format;
        format.setFontUnderline(!c.charFormat().fontUnderline());
        c.mergeCharFormat(format);
    }
    // The selected paragraphs become bulleted items, or plain paragraphs again.
    Q_INVOKABLE void toggleList() {
        QTextCursor c = cursor();
        if (QTextList *list = c.currentList()) {
            for (int i = list->count() - 1; i >= 0; --i)
                list->removeItem(i);
        } else {
            c.createList(QTextListFormat::ListDisc);
        }
    }
    // A table of three waypoints after the selection, as one step of undo.
    Q_INVOKABLE void insertWaypoints() {
        QTextCursor c = cursor();
        c.setPosition(m_end);
        c.movePosition(QTextCursor::EndOfBlock);
        c.beginEditBlock();
        QTextTableFormat format;
        format.setBorder(1);
        format.setCellPadding(4);
        format.setHeaderRowCount(1);
        QTextTable *table = c.insertTable(4, 3, format);
        const QStringList cells{"Waypoint", "Grid", "Time", "WP1", "54S 123 456", "0600",
                                "WP2", "54S 130 470", "0645", "WP3", "54S 142 488", "0730"};
        for (int i = 0; i < cells.size(); ++i)
            table->cellAt(i / 3, i % 3).firstCursorPosition().insertText(cells.at(i));
        c.endEditBlock();
    }

signals:
    void documentChanged();
    void selectionChanged();

private:
    QTextCursor cursor() const {
        if (!m_document || !m_document->textDocument())
            return QTextCursor();
        QTextCursor c(m_document->textDocument());
        c.setPosition(m_start);
        c.setPosition(m_end, QTextCursor::KeepAnchor);
        return c;
    }

    QQuickTextDocument *m_document = nullptr;
    int m_start = 0;
    int m_end = 0;
};

int main(int argc, char **argv) {
    qmlRegisterType<LogFormatter>("Example.Log", 1, 0, "LogFormatter");
    return showDocument(argc, argv, QStringLiteral("richtext"), QStringLiteral("Quick Rich Text"));
}

#include "richtext.moc"
