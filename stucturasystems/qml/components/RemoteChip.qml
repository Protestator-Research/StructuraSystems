pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import StructuraSystems

// Chip in the header of the Online pane that shows the active remote (backend server). Opens a menu with all saved remotes;
// choosing another one connects to it.
Chip {
    id: chip

    /** The user wants to add, change or remove remotes: they are managed in the settings. */
    signal manageRequested()

    readonly property string remoteName: AppController.settings.activeRemoteName

    interactive: true
    enabled: !AppController.busy
    maximumLabelWidth: 160
    leadingIcon: Theme.iconCloud
    trailingIcon: Theme.iconChevronDown
    text: remoteName.length > 0 ? remoteName : qsTr("No remote")
    Accessible.name: qsTr("Remote %1").arg(text)
    ToolTip.visible: hovered && !menu.visible
    ToolTip.text: qsTr("Switch remote")
    ToolTip.delay: Theme.tooltipDelay

    onClicked: menu.popup(chip, 0, chip.height - 8)

    AppMenu {
        id: menu

        MenuItem {
            visible: AppController.settings.remotes.count === 0
            height: visible ? implicitHeight : 0
            enabled: false
            text: qsTr("No remotes yet")
        }

        Repeater {
            model: AppController.settings.remotes

            MenuItem {
                id: entry

                required property string remoteId
                required property string name
                required property bool isActive

                text: name
                // No check mark: it would look as if several remotes could be chosen. The active one is set in bold.
                font.weight: isActive ? Font.DemiBold : Font.Normal
                onTriggered: {
                    if (entry.isActive)
                        return
                    // Switching resets the model, which destroys this item: close the menu first and switch afterwards,
                    // otherwise the menu stays open.
                    const id = entry.remoteId
                    menu.close()
                    Qt.callLater(() => AppController.selectRemote(id))
                }
            }
        }

        MenuSeparator { }

        MenuItem {
            text: qsTr("Manage remotes…")
            icon.source: Theme.iconSettings
            icon.width: Theme.iconSizeSmall
            icon.height: Theme.iconSizeSmall
            onTriggered: chip.manageRequested()
        }
    }
}
