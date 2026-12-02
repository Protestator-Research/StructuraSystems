import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Adds or edits a remote (backend server). The password of an existing remote is never read for the dialog: the field starts
// empty and only replaces the stored password if the user types into it.
AppDialog {
    id: dialog

    readonly property var settings: AppController.settings

    /** Id of the remote being edited, empty when a new one is added. */
    property string remoteId
    readonly property bool editing: remoteId.length > 0
    property string errorText
    property bool passwordEdited: false

    function openForNew() {
        remoteId = ""
        _fill("", "", "", true)
        open()
    }

    function openForEdit(id, name, server, user, remember) {
        remoteId = id
        _fill(name, server, user, remember)
        open()
    }

    function _fill(name, server, user, remember) {
        errorText = ""
        passwordEdited = false
        nameField.text = name
        serverField.text = server
        usernameField.text = user
        passwordField.text = ""
        rememberPassword.checked = remember
    }

    function _submit() {
        if (serverField.text.trim().length === 0) {
            errorText = qsTr("Please enter the server address.")
            return
        }
        const error = editing
            ? settings.updateRemote(remoteId, nameField.text.trim(), serverField.text.trim(), usernameField.text.trim(),
                                    passwordField.text, passwordEdited && passwordField.text.length > 0,
                                    rememberPassword.checked)
            : settings.addRemote(nameField.text.trim(), serverField.text.trim(), usernameField.text.trim(),
                                 passwordField.text, rememberPassword.checked)
        if (error.length > 0) {
            // Stays open, so that the input is not lost.
            errorText = error
            return
        }
        dialog.accept()
    }

    title: editing ? qsTr("Edit remote") : qsTr("Add remote")
    width: 460
    onOpened: (editing ? nameField : serverField).forceActiveFocus()

    footer: DialogFooter {
        TextButton {
            text: qsTr("Cancel")
            onClicked: dialog.reject()
        }
        TextButton {
            text: dialog.editing ? qsTr("Save") : qsTr("Add")
            enabled: !dialog.settings.passwordLoading
            onClicked: dialog._submit()
        }
    }

    ColumnLayout {
        width: dialog.availableWidth
        spacing: Theme.spacingM

        TextField {
            id: nameField
            Layout.fillWidth: true
            placeholderText: qsTr("Name (optional)")
            selectByMouse: true
            selectionColor: Theme.primary
            selectedTextColor: Theme.textOnPrimary
            Accessible.name: qsTr("Name")
            onAccepted: dialog._submit()
        }
        TextField {
            id: serverField
            Layout.fillWidth: true
            placeholderText: qsTr("Server address")
            selectByMouse: true
            selectionColor: Theme.primary
            selectedTextColor: Theme.textOnPrimary
            Accessible.name: qsTr("Server address")
            onTextEdited: dialog.errorText = ""
            onAccepted: dialog._submit()
        }
        RowLayout {
            Layout.fillWidth: true
            spacing: Theme.spacingM
            TextField {
                id: usernameField
                Layout.fillWidth: true
                placeholderText: qsTr("Username")
                selectByMouse: true
                selectionColor: Theme.primary
                selectedTextColor: Theme.textOnPrimary
                Accessible.name: qsTr("Username")
                onTextEdited: dialog.errorText = ""
                onAccepted: dialog._submit()
            }
            TextField {
                id: passwordField
                Layout.fillWidth: true
                placeholderText: dialog.editing ? qsTr("Password (leave empty to keep)") : qsTr("Password")
                echoMode: TextInput.Password
                selectByMouse: true
                selectionColor: Theme.primary
                selectedTextColor: Theme.textOnPrimary
                Accessible.name: qsTr("Password")
                onTextEdited: dialog.passwordEdited = true
                onAccepted: dialog._submit()
            }
        }
        CheckBox {
            id: rememberPassword
            text: qsTr("Remember password")
            enabled: dialog.settings.keychainAvailable
        }
        Label {
            Layout.fillWidth: true
            visible: !dialog.settings.keychainAvailable
            wrapMode: Text.WordWrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodySmall
            text: qsTr("The system keychain is not available. The password cannot be stored securely and is only kept until the application is closed.")
            font: Theme.typeBodySmall
            color: Theme.textOnSurfaceVariant
        }
        Label {
            Layout.fillWidth: true
            visible: dialog.errorText.length > 0
            wrapMode: Text.WordWrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodySmall
            text: dialog.errorText
            font: Theme.typeBodySmall
            color: Theme.error
        }
    }
}
