pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Settings page "Connection": the saved remotes (backend servers). Changes are stored at once; the dialogs for adding,
// editing and removing are in Main.qml (there is one instance of them).
ColumnLayout {
    id: page

    /** The user wants to add a remote. */
    signal addRequested()
    signal editRequested(string remoteId)
    /** The user wants to remove a remote; Main.qml asks first. */
    signal removeRequested(string remoteId, string name)

    spacing: Theme.spacingS

    ListView {
        id: list

        Layout.fillWidth: true
        Layout.preferredHeight: Math.min(contentHeight, 180)
        visible: count > 0
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        model: AppController.settings.remotes
        ScrollBar.vertical: ScrollBar { }

        delegate: RowLayout {
            id: entry

            required property string remoteId
            required property string name
            required property string serverPath
            required property string username
            required property bool isActive

            width: ListView.view.width
            spacing: Theme.spacingS

            Icon {
                source: Theme.iconCheck
                opacity: entry.isActive ? 1 : 0
                Accessible.ignored: !entry.isActive
                Accessible.name: qsTr("Active remote")
            }
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 0
                Label {
                    Layout.fillWidth: true
                    text: entry.name
                    elide: Text.ElideRight
                    font: entry.isActive ? Theme.typeTitleSmall : Theme.typeBodyMedium
                    color: Theme.textOnSurface
                }
                Label {
                    Layout.fillWidth: true
                    elide: Text.ElideMiddle
                    font: Theme.typeLabelSmall
                    color: Theme.textOnSurfaceVariant
                    text: entry.username.length > 0 ? entry.username + "@" + entry.serverPath : entry.serverPath
                }
            }
            IconToolButton {
                iconSource: Theme.iconEdit
                tip: qsTr("Edit remote")
                onClicked: page.editRequested(entry.remoteId)
            }
            IconToolButton {
                iconSource: Theme.iconTrash
                tip: qsTr("Remove remote")
                Accessible.name: qsTr("Remove remote %1").arg(entry.name)
                // The connected remote cannot be removed (AppController.removeRemote refuses it with a hint).
                onClicked: page.removeRequested(entry.remoteId, entry.name)
            }
        }
    }

    Label {
        Layout.fillWidth: true
        visible: list.count === 0
        wrapMode: Text.Wrap
        lineHeightMode: Text.FixedHeight
        lineHeight: Theme.lineHeightBodyMedium
        color: Theme.textOnSurfaceVariant
        text: qsTr("No remote yet. Add the server you want to work with.")
    }

    TextButton {
        text: qsTr("Add remote…")
        onClicked: page.addRequested()
    }
}
