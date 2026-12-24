import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Adds or edits a remote (backend server). The password of an existing remote is never read for the dialog: the field starts
// empty and only replaces the stored password if the user types into it.
//
// An https address is checked before it is saved (when adding, and when editing only if the address changed): only a TLS handshake,
// nothing of the remote's credentials is sent. A certificate that is not valid is shown in the CertificateDialog; trusting it saves
// the remote together with its fingerprint, declining returns here with all input kept. A server that cannot be reached is saved as
// before; the question comes with the first login then.
AppDialog {
    id: dialog

    readonly property var settings: AppController.settings

    /** Id of the remote being edited, empty when a new one is added. */
    property string remoteId
    readonly property bool editing: remoteId.length > 0
    property string errorText
    property bool passwordEdited: false
    /** A certificate check is running; the input is locked and its answer is awaited. */
    property bool checking: false
    /** Id of the running check (answers with another id are old), see AppController::checkRemoteCertificate. */
    property int checkId: 0
    /** The address that is checked: what is saved is exactly this, not what the field says later. */
    property string checkedAddress: ""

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
        _cancelCheck()
        errorText = ""
        passwordEdited = false
        nameField.text = name
        serverField.text = server
        usernameField.text = user
        passwordField.text = ""
        rememberPassword.checked = remember
    }

    // Drops a running check: its answer is ignored from now on.
    function _cancelCheck() {
        if (checkId !== 0 || checking)
            AppController.cancelRemoteCertificateCheck()
        checkId = 0
        checking = false
    }

    function _submit() {
        if (checking)
            return
        const server = serverField.text.trim()
        if (server.length === 0) {
            errorText = qsTr("Please enter the server address.")
            return
        }
        // What would be refused anyway is refused before the server is asked about anything.
        const problem = settings.remoteProblem(remoteId, server, usernameField.text.trim())
        if (problem.length > 0) {
            errorText = problem
            return
        }
        if (editing && !settings.remoteAddressChanged(remoteId, server)) {
            _save(server, "")
            return
        }
        checkedAddress = server
        checking = true
        errorText = ""
        checkId = AppController.checkRemoteCertificate(server)
        if (checkId === 0) {
            // Nothing to check (http:// or no scheme): saved as always.
            checking = false
            _save(server, "")
        }
    }

    function _save(server, fingerprint) {
        const error = editing
            ? settings.updateRemote(remoteId, nameField.text.trim(), server, usernameField.text.trim(),
                                    passwordField.text, passwordEdited && passwordField.text.length > 0,
                                    rememberPassword.checked, fingerprint)
            : settings.addRemote(nameField.text.trim(), server, usernameField.text.trim(),
                                 passwordField.text, rememberPassword.checked, fingerprint)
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
    // Every way out (Cancel, Escape, saved) ends a check that is still running; its answer is ignored.
    onClosed: _cancelCheck()

    footer: DialogFooter {
        TextButton {
            text: qsTr("Cancel")
            onClicked: dialog.reject()
        }
        TextButton {
            text: dialog.checking ? qsTr("Checking certificate…") : (dialog.editing ? qsTr("Save") : qsTr("Add"))
            enabled: !dialog.settings.passwordLoading && !dialog.checking
            onClicked: dialog._submit()
        }
    }

    Connections {
        target: AppController

        function onRemoteCertificateChecked(requestId, outcome, details) {
            // An answer to a check that was cancelled, replaced or belongs to a closed dialog is ignored.
            if (!dialog.checking || requestId !== dialog.checkId)
                return
            dialog.checking = false
            dialog.checkId = 0
            if (outcome === 1) {
                certificateDialog.openFor(details)
                return
            }
            // Valid, or the server could not be checked (not reachable, proxy, ...): saved as before, without a fingerprint.
            dialog._save(dialog.checkedAddress, "")
        }
    }

    // The certificate was not valid: trusting it saves the remote with its fingerprint, declining returns to this dialog.
    CertificateDialog {
        id: certificateDialog

        onTrusted: fingerprint => dialog._save(dialog.checkedAddress, fingerprint)
        onDeclined: dialog.errorText = qsTr("The certificate was not trusted. The remote was not saved.")
    }

    ColumnLayout {
        width: dialog.availableWidth
        spacing: Theme.spacingM
        // The input cannot change while the server is checked: what is saved is what was checked.
        enabled: !dialog.checking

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
            visible: dialog.checking
            wrapMode: Text.WordWrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodySmall
            text: qsTr("Checking the certificate of the server…")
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
