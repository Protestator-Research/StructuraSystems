pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import StructuraSystems

// Right side panel: the commits of the current online project as a timeline. The commits of the current branch come
// first, the commits of other branches follow in their own section.
Pane {
    id: panel

    property string branchName
    readonly property int count: AppController.commitHistory.count

    signal checkoutRequested(string commitId)
    /** The user wants a new branch that starts at the given commit. */
    signal newBranchRequested(string commitId)
    signal closeRequested()

    padding: 0
    Material.background: Theme.surfaceContainerLow

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: Theme.spacingL
            Layout.rightMargin: Theme.spacingS
            Layout.topMargin: Theme.spacingS
            spacing: 0

            Label {
                Layout.fillWidth: true
                text: panel.branchName.length > 0 ? qsTr("History · %1").arg(panel.branchName) : qsTr("History")
                elide: Text.ElideRight
                font: Theme.typeTitleLarge
                color: Theme.textOnSurface
            }
            IconToolButton {
                iconSource: Theme.iconRefresh
                tip: qsTr("Refresh history")
                enabled: AppController.currentDocumentReachable && !AppController.historyLoading
                onClicked: AppController.refreshHistory()
            }
            IconToolButton {
                iconSource: Theme.iconClose
                tip: qsTr("Close history")
                onClicked: panel.closeRequested()
            }
        }

        ProgressBar {
            Layout.fillWidth: true
            Layout.leftMargin: Theme.spacingM
            Layout.rightMargin: Theme.spacingM
            indeterminate: true
            visible: AppController.historyLoading
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            ListView {
                id: list

                anchors.fill: parent
                model: AppController.commitHistory
                clip: true
                currentIndex: -1
                keyNavigationEnabled: true
                activeFocusOnTab: true
                // The focus ring is for the keyboard only: a mouse or touch press hides it until the next key or Tab.
                property bool keyboardFocus: false
                onActiveFocusChanged: {
                    if (activeFocus) {
                        keyboardFocus = true
                        // Keyboard focus is always visible: without a current row the first one becomes current.
                        if (currentIndex < 0 && count > 0)
                            currentIndex = 0
                    }
                }
                Keys.onPressed: keyboardFocus = true
                TapHandler {
                    acceptedButtons: Qt.AllButtons
                    onPressedChanged: if (pressed) list.keyboardFocus = false
                }
                topMargin: Theme.spacingXs
                bottomMargin: Theme.spacingM
                boundsBehavior: Flickable.StopAtBounds
                ScrollBar.vertical: ScrollBar { }

                section.property: "onBranch"
                section.criteria: ViewSection.FullString
                section.delegate: Item {
                    id: sectionItem

                    required property string section
                    readonly property bool onBranch: section === "true"
                    // Without commits of other branches there is only one section and it needs no heading.
                    readonly property bool needed: AppController.commitHistory.otherCount > 0

                    width: ListView.view.width
                    height: needed ? 40 : 0
                    visible: needed

                    Label {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.leftMargin: Theme.spacingL
                        anchors.rightMargin: Theme.spacingL
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: Theme.spacingS
                        elide: Text.ElideRight
                        text: sectionItem.onBranch
                              ? (panel.branchName.length > 0 ? qsTr("On %1").arg(panel.branchName) : qsTr("On this branch"))
                              : qsTr("Other commits")
                        font: Theme.typeTitleSmall
                        color: Theme.textOnSurfaceVariant
                    }
                }

                delegate: ItemDelegate {
                    id: entry

                    required property int index
                    required property string commitId
                    required property string shortId
                    required property string description
                    required property date created
                    required property bool isCurrent
                    required property bool isBranchHead
                    required property var headOf
                    required property bool onBranch

                    readonly property bool expanded: ListView.isCurrentItem
                    readonly property bool lineAbove: index > 0 && ListView.previousSection === ListView.section
                    readonly property bool lineBelow: index < ListView.view.count - 1 && ListView.nextSection === ListView.section
                    // Vertical centre of the dot: top margin of the text column plus half of its first line.
                    readonly property real dotY: Theme.spacingM + Theme.lineHeightBodyMedium / 2
                    readonly property string title: description.length > 0 ? description : qsTr("(no description)")

                    width: ListView.view.width
                    padding: 0
                    implicitHeight: Math.max(72, implicitContentHeight + topPadding + bottomPadding)
                    leftPadding: Theme.spacingS
                    rightPadding: Theme.spacingM
                    hoverEnabled: true
                    highlighted: expanded
                    background: ListItemBackground { focused: list.activeFocus && list.keyboardFocus && entry.ListView.isCurrentItem }
                    onClicked: list.currentIndex = expanded ? -1 : index
                    onDoubleClicked: if (!isCurrent && !AppController.busy) panel.checkoutRequested(commitId)

                    ToolTip.visible: hovered && !expanded
                    ToolTip.text: title
                    ToolTip.delay: Theme.tooltipDelay

                    contentItem: RowLayout {
                        spacing: Theme.spacingXs

                        // ---- timeline: line and dot
                        Item {
                            Layout.preferredWidth: Theme.spacingXxl - Theme.spacingXs
                            Layout.fillHeight: true

                            Rectangle {
                                x: Math.round((parent.width - width) / 2)
                                y: entry.lineAbove ? 0 : entry.dotY
                                width: 2
                                height: (entry.lineBelow ? parent.height : entry.dotY) - y
                                color: Theme.outlineVariant
                            }
                            Rectangle {
                                x: Math.round((parent.width - width) / 2)
                                y: entry.dotY - height / 2
                                width: entry.isCurrent ? 14 : 12
                                height: width
                                radius: width / 2
                                color: entry.isCurrent ? Theme.primary : Theme.surfaceContainerLow
                                border.width: entry.isCurrent ? 0 : 2
                                border.color: entry.onBranch ? Theme.primary : Theme.textOnSurfaceVariant

                                // Ring around the commit that is loaded in the editor.
                                Rectangle {
                                    anchors.centerIn: parent
                                    visible: entry.isCurrent
                                    width: parent.width + 8
                                    height: width
                                    radius: width / 2
                                    color: "transparent"
                                    border.width: 2
                                    border.color: Theme.primaryContainer
                                }
                            }
                        }

                        // ---- text
                        ColumnLayout {
                            Layout.fillWidth: true
                            Layout.topMargin: Theme.spacingM
                            Layout.bottomMargin: Theme.spacingM
                            spacing: Theme.spacingXs

                            Label {
                                Layout.fillWidth: true
                                text: entry.title
                                elide: entry.expanded ? Text.ElideNone : Text.ElideRight
                                wrapMode: entry.expanded ? Text.Wrap : Text.NoWrap
                                lineHeightMode: Text.FixedHeight
                                lineHeight: Theme.lineHeightBodyMedium
                                font: entry.isCurrent ? Theme.typeTitleSmall : Theme.typeBodyMedium
                                // Commits of other branches are only de-emphasised by the colour role.
                                color: entry.highlighted ? Theme.textOnSecondaryContainer
                                                         : entry.onBranch ? Theme.textOnSurface : Theme.textOnSurfaceVariant
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                spacing: Theme.spacingS

                                Label {
                                    text: Theme.formatCommitDate(entry.created)
                                    visible: text.length > 0
                                    font: Theme.typeBodySmall
                                    color: entry.highlighted ? Theme.textOnSecondaryContainer : Theme.textOnSurfaceVariant
                                }
                                Label {
                                    text: entry.shortId
                                    font: Theme.typeCodeSmall
                                    color: entry.highlighted ? Theme.textOnSecondaryContainer : Theme.textOnSurfaceVariant
                                }
                                Item {
                                    Layout.fillWidth: true
                                }
                            }

                            Flow {
                                Layout.fillWidth: true
                                spacing: Theme.spacingS
                                visible: entry.headOf.length > 0

                                Repeater {
                                    model: entry.headOf

                                    Chip {
                                        required property string modelData

                                        text: modelData
                                        leadingIcon: Theme.iconBranch
                                        containerColor: Theme.primaryContainer
                                        contentColor: Theme.textOnPrimaryContainer
                                    }
                                }
                            }

                            // ---- details of the selected commit
                            ColumnLayout {
                                Layout.fillWidth: true
                                visible: entry.expanded
                                spacing: Theme.spacingS

                                Label {
                                    Layout.fillWidth: true
                                    text: entry.commitId
                                    elide: Text.ElideRight
                                    font: Theme.typeCodeSmall
                                    color: Theme.textOnSurfaceVariant
                                }
                                Flow {
                                    Layout.fillWidth: true
                                    spacing: Theme.spacingS

                                    FilledButton {
                                        filled: !entry.isCurrent
                                        text: entry.isCurrent ? qsTr("Currently open") : qsTr("Open this commit")
                                        enabled: !entry.isCurrent && !AppController.busy
                                        icon.source: Theme.iconHistory
                                        icon.width: Theme.iconSizeSmall
                                        icon.height: Theme.iconSizeSmall
                                        onClicked: panel.checkoutRequested(entry.commitId)
                                    }
                                    TonalButton {
                                        text: qsTr("Create branch here")
                                        enabled: !AppController.busy && AppController.currentDocumentReachable
                                        icon.source: Theme.iconBranch
                                        icon.width: Theme.iconSizeSmall
                                        icon.height: Theme.iconSizeSmall
                                        onClicked: panel.newBranchRequested(entry.commitId)
                                    }
                                }
                            }
                        }
                    }
                }
            }

            BusyIndicator {
                anchors.centerIn: parent
                running: visible
                visible: AppController.historyLoading && panel.count === 0
            }

            EmptyState {
                anchors.fill: parent
                visible: !AppController.historyLoading && panel.count === 0
                iconSource: Theme.iconHistory
                title: AppController.currentDocumentReachable ? qsTr("No commits yet") : qsTr("Not connected")
                text: AppController.currentDocumentReachable
                      ? qsTr("The project has no commits on the server. Commit your changes to start the history.")
                      : qsTr("Connect to the remote of this project to see its branches and commits.")
            }
        }
    }
}
