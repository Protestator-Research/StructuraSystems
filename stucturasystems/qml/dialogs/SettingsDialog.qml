import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import StructuraSystems

// Application settings: working directory, remotes (server connections), libraries and appearance.
AppDialog {
    id: dialog

    readonly property var settings: AppController.settings

    /** Forwarded from the libraries page; the dialogs for them are in Main.qml. */
    signal addUsageRequested()
    signal removeUsageRequested(string usageId, string usedProjectName)
    /** Forwarded from the remotes list; the dialogs for them are in Main.qml. Remotes are stored at once, not with Save. */
    signal addRemoteRequested()
    signal editRemoteRequested(string remoteId)
    signal removeRemoteRequested(string remoteId, string name)

    title: qsTr("Settings")
    width: 520
    // Never taller than the window; the content scrolls.
    height: Math.min(implicitHeight, (Overlay.overlay ? Overlay.overlay.height : 800) - 24)

    onAboutToShow: {
        directory.text = settings.workingDirectory
        autoConnect.checked = settings.autoConnect
        theme.currentIndex = settings.themeMode
        startView.currentIndex = settings.startView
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
        // The content is never wider than the view; the (invisible) horizontal bar would cover the bottom of the last control and take its clicks.
        ScrollBar.horizontal.policy: ScrollBar.AlwaysOff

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
            // Three segments need about 340px, so the label sits above the control to fit the 520px dialog.
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 6
                Label {
                    text: qsTr("Start with")
                    color: Theme.textOnSurfaceVariant
                }
                SegmentedControl {
                    id: startView
                    model: [qsTr("Last used"), qsTr("Local projects"), qsTr("Online projects")]
                }
            }

            SectionHeader { text: qsTr("Connection"); iconSource: Theme.iconConnection }
            Label {
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                lineHeightMode: Text.FixedHeight
                lineHeight: Theme.lineHeightBodySmall
                font: Theme.typeBodySmall
                color: Theme.textOnSurfaceVariant
                text: qsTr("The remotes are the servers you can connect to. Changes to them are stored at once; the active one is chosen in the Online panel.")
            }
            RemoteSettingsList {
                Layout.fillWidth: true
                onAddRequested: dialog.addRemoteRequested()
                onEditRequested: remoteId => dialog.editRemoteRequested(remoteId)
                onRemoveRequested: (remoteId, name) => dialog.removeRemoteRequested(remoteId, name)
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
        settings.autoConnect = autoConnect.checked
        settings.themeMode = theme.currentIndex
        settings.startView = startView.currentIndex
        settings.save()
        // The connection settings may have been changed: a failed automatic connect may be tried again.
        AppController.resetAutoConnectFailure()
    }
}
