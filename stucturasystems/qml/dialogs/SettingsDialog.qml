import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import StructuraSystems

// Application settings: working directory, server connection, libraries and appearance.
AppDialog {
    id: dialog

    readonly property var settings: AppController.settings

    /** Forwarded from the libraries page; the dialogs for them are in Main.qml. */
    signal addUsageRequested()
    signal removeUsageRequested(string usageId, string usedProjectName)
    // The password is loaded lazily from the keychain; do not replace what the user typed meanwhile.
    property bool passwordEdited: false

    Connections {
        target: dialog.settings
        function onPasswordChanged() {
            if (!dialog.passwordEdited)
                password.text = dialog.settings.password
        }
    }

    title: qsTr("Settings")
    width: 520
    // Never taller than the window; the content scrolls.
    height: Math.min(implicitHeight, (Overlay.overlay ? Overlay.overlay.height : 800) - 24)

    onAboutToShow: {
        directory.text = settings.workingDirectory
        server.text = settings.serverPath
        username.text = settings.username
        passwordEdited = false
        password.text = settings.password
        rememberPassword.checked = settings.rememberPassword
        autoConnect.checked = settings.autoConnect
        theme.currentIndex = settings.themeMode
        libraries.refresh()
    }

    FolderDialog {
        id: folderDialog
        title: qsTr("Choose the working directory")
        currentFolder: dialog.settings.workingDirectoryUrl
        onAccepted: {
            const path = decodeURIComponent(selectedFolder.toString())
            directory.text = path.replace(Qt.platform.os === "windows" ? /^file:\/\/\// : /^file:\/\//, "")
        }
    }

    component SectionHeader: RowLayout {
        property alias text: label.text
        property url iconSource

        Layout.fillWidth: true
        Layout.topMargin: Theme.spacingXs
        spacing: Theme.spacingS

        Icon { source: parent.iconSource }
        Label {
            id: label
            font: Theme.typeTitleMedium
            color: Theme.textOnSurface
        }
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 1
            color: Theme.outlineVariant
        }
    }

    // The content scrolls if the window is too small for it (the libraries and their project usages make it long).
    ScrollView {
        id: scroll

        anchors.fill: parent
        contentWidth: availableWidth
        clip: true

        ColumnLayout {
            width: scroll.availableWidth
            spacing: Theme.spacingM

            SectionHeader { text: qsTr("General"); iconSource: Theme.iconFolder }
            RowLayout {
                Layout.fillWidth: true
                TextField {
                    id: directory
                    Layout.fillWidth: true
                    placeholderText: qsTr("Working directory")
                    selectByMouse: true
                    selectionColor: Theme.primary
                    selectedTextColor: Theme.textOnPrimary
                }
                IconToolButton {
                    iconSource: Theme.iconOpenFolder
                    tip: qsTr("Browse…")
                    onClicked: folderDialog.open()
                }
            }

            SectionHeader { text: qsTr("Connection"); iconSource: Theme.iconConnection }
            TextField {
                id: server
                Layout.fillWidth: true
                placeholderText: qsTr("Server address")
                selectByMouse: true
                selectionColor: Theme.primary
                selectedTextColor: Theme.textOnPrimary
            }
            RowLayout {
                Layout.fillWidth: true
                spacing: Theme.spacingM
                TextField {
                    id: username
                    Layout.fillWidth: true
                    placeholderText: qsTr("Username")
                    selectByMouse: true
                    selectionColor: Theme.primary
                    selectedTextColor: Theme.textOnPrimary
                }
                TextField {
                    id: password
                    Layout.fillWidth: true
                    placeholderText: qsTr("Password")
                    echoMode: TextInput.Password
                    onTextEdited: dialog.passwordEdited = true
                    selectByMouse: true
                    selectionColor: Theme.primary
                    selectedTextColor: Theme.textOnPrimary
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
            CheckBox {
                id: autoConnect
                text: qsTr("Connect automatically when Online is opened")
            }

            SectionHeader { text: qsTr("Libraries"); iconSource: Theme.iconProject }
            LibrarySettings {
                id: libraries
            onAddUsageRequested: dialog.addUsageRequested()
            onRemoveUsageRequested: (usageId, name) => dialog.removeUsageRequested(usageId, name)
                Layout.fillWidth: true
            }

            SectionHeader { text: qsTr("Appearance"); iconSource: Theme.iconDarkMode }
            SegmentedControl {
                id: theme
                model: [qsTr("System"), qsTr("Light"), qsTr("Dark")]
            }
        }
    }

    footer: DialogFooter {
        TextButton {
            text: qsTr("Cancel")
            onClicked: dialog.reject()
        }
        TextButton {
            text: qsTr("Save")
            enabled: !dialog.settings.passwordLoading
            onClicked: dialog.accept()
        }
    }

    onAccepted: {
        settings.workingDirectory = directory.text.trim()
        settings.serverPath = server.text.trim()
        settings.username = username.text.trim()
        settings.password = password.text
        settings.rememberPassword = rememberPassword.checked
        settings.autoConnect = autoConnect.checked
        settings.themeMode = theme.currentIndex
        settings.save()
        // The connection data may have been corrected: a failed automatic connect may be tried again.
        AppController.resetAutoConnectFailure()
    }
}
