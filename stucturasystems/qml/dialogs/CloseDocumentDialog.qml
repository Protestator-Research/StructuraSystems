import QtQuick
import QtQuick.Controls
import StructuraSystems

// Asks for confirmation before a document with unsaved changes is closed.
AppDialog {
    id: dialog

    property int documentIndex: -1
    property string documentTitle

    function openFor(index, title) {
        documentIndex = index
        documentTitle = title
        open()
    }

    title: qsTr("Close without saving?")
    footer: DialogFooter {
        TextButton {
            text: qsTr("Cancel")
            onClicked: dialog.reject()
        }
        TextButton {
            text: qsTr("Close without saving")
            destructive: true
            onClicked: dialog.discard()
        }
    }

    contentItem: Item {
        implicitWidth: 340
        implicitHeight: message.implicitHeight

        Label {
            id: message
            width: parent.width
            wrapMode: Text.Wrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodyMedium
            text: qsTr("\"%1\" has changes that were not saved. They will be lost if you close it.").arg(dialog.documentTitle)
        }
    }

    function discard() {
        AppController.closeDocument(documentIndex)
        close()
    }
}
