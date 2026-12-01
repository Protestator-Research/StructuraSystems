import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Commit message input for the current online document.
AppDialog {
    id: dialog

    title: qsTr("Commit changes")
    width: 460

    onAboutToShow: message.text = ""
    onOpened: message.forceActiveFocus()

    ColumnLayout {
        anchors.fill: parent
        spacing: Theme.spacingS

        Label {
            Layout.fillWidth: true
            text: qsTr("Describe what you changed. The message is stored with the commit on the server.")
            wrapMode: Text.Wrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodyMedium
            color: Theme.textOnSurfaceVariant
        }
        TextArea {
            id: message
            Layout.fillWidth: true
            Layout.preferredHeight: 110
            placeholderText: qsTr("Commit message")
            wrapMode: TextEdit.Wrap
            selectByMouse: true
            selectionColor: Theme.primary
            selectedTextColor: Theme.textOnPrimary
            Keys.onPressed: event => {
                if ((event.key === Qt.Key_Return || event.key === Qt.Key_Enter)
                        && (event.modifiers & Qt.ControlModifier) && commitButton.enabled) {
                    commitButton.clicked()
                    event.accepted = true
                }
            }
        }
    }

    footer: DialogFooter {
        TextButton {
            text: qsTr("Cancel")
            onClicked: dialog.reject()
        }
        TextButton {
            id: commitButton
            text: qsTr("Commit")
            enabled: message.text.trim().length > 0
            onClicked: dialog.accept()
        }
    }

    onAccepted: AppController.commitCurrent(message.text.trim())
}
