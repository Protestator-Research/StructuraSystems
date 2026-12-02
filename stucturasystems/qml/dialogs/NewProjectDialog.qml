import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Creates a local project or, when connected, a project on the server.
AppDialog {
    id: dialog

    readonly property bool online: kind.currentIndex === 1

    function openNew(preferOnline) {
        kind.currentIndex = preferOnline && AppController.connected ? 1 : 0
        open()
    }

    title: qsTr("New project")
    width: 460

    onAboutToShow: {
        nameField.text = ""
        descriptionField.text = ""
        visibility.currentIndex = 0
    }
    onOpened: nameField.forceActiveFocus()

    ColumnLayout {
        anchors.fill: parent
        spacing: Theme.spacingM

        SegmentedControl {
            id: kind
            Layout.alignment: Qt.AlignHCenter
            model: [qsTr("Local"), qsTr("Online")]
            disabledIndexes: AppController.connected ? [] : [1]
        }
        Label {
            Layout.fillWidth: true
            visible: !AppController.connected
            text: qsTr("Connect to the server to create online projects.")
            color: Theme.textOnSurfaceVariant
            font: Theme.typeBodySmall
            horizontalAlignment: Text.AlignHCenter
        }
        TextField {
            id: nameField
            Layout.fillWidth: true
            placeholderText: qsTr("Name")
            selectByMouse: true
            selectionColor: Theme.primary
            selectedTextColor: Theme.textOnPrimary
            onAccepted: if (create.enabled) create.clicked()
        }
        TextField {
            id: descriptionField
            Layout.fillWidth: true
            placeholderText: qsTr("Description (optional)")
            selectByMouse: true
            selectionColor: Theme.primary
            selectedTextColor: Theme.textOnPrimary
            onAccepted: if (create.enabled) create.clicked()
        }
        ColumnLayout {
            Layout.fillWidth: true
            visible: dialog.online
            spacing: Theme.spacingS
            Label {
                text: qsTr("Visibility")
                color: Theme.textOnSurfaceVariant
            }
            SegmentedControl {
                id: visibility
                model: [qsTr("Private"), qsTr("Internal"), qsTr("Public")]
            }
        }
    }

    footer: DialogFooter {
        TextButton {
            text: qsTr("Cancel")
            onClicked: dialog.reject()
        }
        TextButton {
            id: create
            text: qsTr("Create")
            enabled: nameField.text.trim().length > 0
            onClicked: dialog.accept()
        }
    }

    onAccepted: {
        const name = nameField.text.trim()
        const description = descriptionField.text.trim()
        if (online)
            AppController.createOnlineProject(name, description, ["Private", "Internal", "Public"][visibility.currentIndex])
        else
            AppController.createLocalProject(name, description)
    }
}
