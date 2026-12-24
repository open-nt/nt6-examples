import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Example.Log

Rectangle {
    width: 720; height: 440; color: "#f4f6fa"

    LogFormatter {
        id: formatter
        document: log.textDocument
        selectionStart: log.selectionStart
        selectionEnd: log.selectionEnd
    }

    ColumnLayout {
        anchors.fill: parent; anchors.margins: 12; spacing: 8

        RowLayout {
            spacing: 6
            Button { text: "Bold"; font.bold: true; onClicked: formatter.toggleBold() }
            Button { text: "Italic"; font.italic: true; onClicked: formatter.toggleItalic() }
            Button { text: "Underline"; font.underline: true; onClicked: formatter.toggleUnderline() }
            Button { text: "Bullets"; onClicked: formatter.toggleList() }
            Button { text: "Waypoints"; onClicked: formatter.insertWaypoints() }
            Button { text: "Undo"; enabled: log.canUndo; onClicked: log.undo() }
            Button { text: "Redo"; enabled: log.canRedo; onClicked: log.redo() }
        }

        Rectangle {
            Layout.fillWidth: true; Layout.fillHeight: true
            color: "white"; border.color: "#b8c0cc"; radius: 4

            TextEdit {
                id: log
                anchors.fill: parent; anchors.margins: 10
                focus: true
                wrapMode: TextEdit.Wrap
                textFormat: TextEdit.RichText
                font.pixelSize: 15
                selectByMouse: true
                persistentSelection: true
                text: "<h3>Mission log</h3>"
                      + "<p><b>0540</b> Patrol <i>Kestrel</i> departs the harbour, all systems green.</p>"
                      + "<ul><li>Radio check complete</li><li>GNSS fix: 12 satellites</li></ul>"
                      + "<p>Select text and use the buttons above to format it.</p>"
                Component.onCompleted: select(53, 70)
            }
        }

        Label {
            text: log.lineCount + " lines, " + log.length + " characters"
                  + (log.textDocument.modified ? ", edited" : "")
            color: "#556070"
        }
    }
}
