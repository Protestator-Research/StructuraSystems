pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import StructuraSystems

// Chip in the top bar that shows the branch of the current online document. Opens a menu with all branches.
Chip {
    id: chip

    property string branchName
    /** True while an older commit is shown instead of the head of the branch. */
    property bool detached: false

    signal branchSelected(string branchId, string branchName)
    /** The user wants a new branch that starts at the commit loaded in the document. */
    signal newBranchRequested()

    interactive: true
    maximumLabelWidth: 160
    leadingIcon: Theme.iconBranch
    trailingIcon: Theme.iconChevronDown
    containerColor: detached ? Theme.warningContainer : "transparent"
    contentColor: detached ? Theme.textOnWarningContainer : Theme.textOnSurface
    text: branchName.length > 0 ? branchName : qsTr("Branch")
    Accessible.name: qsTr("Branch %1").arg(text)
    ToolTip.visible: hovered && !menu.visible
    ToolTip.text: qsTr("Switch branch")
    ToolTip.delay: Theme.tooltipDelay

    onClicked: menu.popup(chip, 0, chip.height - 8)

    AppMenu {
        id: menu

        MenuItem {
            visible: AppController.branches.count === 0
            height: visible ? implicitHeight : 0
            enabled: false
            text: AppController.historyLoading ? qsTr("Loading branches…") : qsTr("No branches found")
        }

        Repeater {
            model: AppController.branches

            MenuItem {
                id: entry

                required property string name
                required property string branchId
                required property bool isDefault
                required property bool isCurrent

                text: isDefault ? qsTr("%1  (default)").arg(name) : name
                checkable: true
                checked: isCurrent
                onTriggered: {
                    // The check mark follows the document, not the click.
                    checked = Qt.binding(() => entry.isCurrent)
                    if (!entry.isCurrent)
                        chip.branchSelected(entry.branchId, entry.name)
                }
            }
        }

        MenuSeparator { }

        MenuItem {
            text: qsTr("New branch…")
            enabled: chip.enabled && !AppController.busy && AppController.connected
            icon.source: Theme.iconAdd
            icon.width: Theme.iconSizeSmall
            icon.height: Theme.iconSizeSmall
            onTriggered: chip.newBranchRequested()
        }
    }
}
