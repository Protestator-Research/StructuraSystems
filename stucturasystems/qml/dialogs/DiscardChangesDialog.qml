import QtQuick
import QtQuick.Controls
import StructuraSystems

// Asks for confirmation before the content of a document with unsaved changes is replaced (branch switch, commit checkout).
AppDialog {
    id: dialog

    property string message
    property string confirmText: qsTr("Discard changes")
    /** Function that is called when the user confirms. */
    property var action: null

    function openFor(dialogTitle, text, buttonText, callback) {
        title = dialogTitle
        message = text
        confirmText = buttonText
        action = callback
        open()
    }

    footer: DialogFooter {
        TextButton {
            text: qsTr("Cancel")
            onClicked: dialog.reject()
        }
        TextButton {
            text: dialog.confirmText
            destructive: true
            onClicked: dialog.accept()
        }
    }

    contentItem: Item {
        implicitWidth: 360
        implicitHeight: label.implicitHeight

        Label {
            id: label
            width: parent.width
            wrapMode: Text.Wrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodyMedium
            text: dialog.message
        }
    }

    onAccepted: {
        const callback = action
        action = null
        if (callback)
            callback()
    }
    onRejected: action = null
}
