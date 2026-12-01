pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import StructuraSystems

// Side panel "Digital Twins": the online projects that have digital twins on the server.
// The twins are loaded in the background after the project list, see AppController.twinsLoading.
Pane {
    id: pane

    readonly property bool available: AppController.connected && AppController.currentDocument !== null
                                      && AppController.currentDocument.isOnline
    readonly property int projectCount: AppController.digitalTwinProjects.count

    signal createRequested()
    signal settingsRequested()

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
                text: qsTr("Digital twins")
                font: Theme.typeTitleLarge
                color: Theme.textOnSurface
            }
            IconToolButton {
                iconSource: Theme.iconRefresh
                tip: qsTr("Refresh digital twins")
                enabled: AppController.connected && !AppController.twinsLoading
                onClicked: AppController.refreshDigitalTwins()
            }
            IconToolButton {
                iconSource: Theme.iconAdd
                tip: pane.available ? qsTr("Create digital twin")
                                    : qsTr("Open an online project to create a digital twin from it.")
                enabled: pane.available && !AppController.busy
                onClicked: pane.createRequested()
            }
        }

        ProgressBar {
            Layout.fillWidth: true
            Layout.leftMargin: Theme.spacingM
            Layout.rightMargin: Theme.spacingM
            indeterminate: true
            visible: AppController.twinsLoading
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            ListView {
                id: list

                anchors.fill: parent
                visible: AppController.connected
                model: AppController.digitalTwinProjects
                clip: true
                currentIndex: -1
                keyNavigationEnabled: true
                activeFocusOnTab: true
                boundsBehavior: Flickable.StopAtBounds
                ScrollBar.vertical: ScrollBar { }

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

                Keys.onReturnPressed: if (currentIndex >= 0) AppController.openDigitalTwinProject(currentIndex)
                Keys.onEnterPressed: if (currentIndex >= 0) AppController.openDigitalTwinProject(currentIndex)

                delegate: ItemDelegate {
                    id: entry

                    required property int index
                    required property string name
                    required property string description
                    required property int twinCount
                    required property var twins

                    width: ListView.view.width
                    implicitHeight: Math.max(56, implicitContentHeight + topPadding + bottomPadding)
                    leftPadding: Theme.spacingL
                    rightPadding: Theme.spacingL
                    highlighted: ListView.isCurrentItem
                    hoverEnabled: true
                    background: ListItemBackground { focused: list.activeFocus && list.keyboardFocus && entry.ListView.isCurrentItem }
                    onClicked: list.currentIndex = index
                    onDoubleClicked: AppController.openDigitalTwinProject(index)

                    ToolTip.visible: hovered && description.length > 0
                    ToolTip.text: description
                    ToolTip.delay: Theme.tooltipDelay

                    contentItem: ColumnLayout {
                        spacing: Theme.spacingXs

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: Theme.spacingL
                            Icon {
                                source: Theme.iconOnlineProject
                                color: entry.highlighted ? Theme.textOnSecondaryContainer : Theme.textOnSurfaceVariant
                            }
                            Label {
                                Layout.fillWidth: true
                                text: entry.name
                                elide: Text.ElideRight
                                font: Theme.typeBodyLarge
                                color: entry.highlighted ? Theme.textOnSecondaryContainer : Theme.textOnSurface
                            }
                            Label {
                                text: qsTr("%n twin(s)", "", entry.twinCount)
                                font: Theme.typeBodyMedium
                                color: entry.highlighted ? Theme.textOnSecondaryContainer : Theme.textOnSurfaceVariant
                            }
                        }

                        Repeater {
                            model: entry.twins

                            RowLayout {
                                id: twin

                                required property var modelData

                                Layout.fillWidth: true
                                Layout.leftMargin: Theme.iconSize + Theme.spacingL
                                spacing: Theme.spacingS

                                Icon {
                                    size: Theme.iconSizeSmall
                                    color: entry.highlighted ? Theme.textOnSecondaryContainer : Theme.textOnSurfaceVariant
                                    source: Theme.iconTwin
                                }
                                Label {
                                    Layout.fillWidth: true
                                    text: twin.modelData.name
                                    elide: Text.ElideRight
                                    font: Theme.typeBodyMedium
                                    color: entry.highlighted ? Theme.textOnSecondaryContainer : Theme.textOnSurface
                                }
                                Label {
                                    text: twin.modelData.commitId.length > 0
                                          ? qsTr("Commit %1").arg(twin.modelData.commitId.substring(0, 8)) : ""
                                    font: Theme.typeCodeSmall
                                    color: Theme.textOnSurfaceVariant

                                    HoverHandler { id: commitHover }
                                    ToolTip.visible: commitHover.hovered && twin.modelData.commitId.length > 0
                                    ToolTip.text: twin.modelData.commitId
                                    ToolTip.delay: Theme.tooltipDelay
                                }
                            }
                        }
                    }
                }
            }

            EmptyState {
                anchors.fill: parent
                visible: !AppController.connected
                iconSource: Theme.iconCloud
                title: qsTr("Not connected")
                text: qsTr("Connect to your SysML v2 server to see the projects that have digital twins.")

                TextButton {
                    text: qsTr("Open settings")
                    icon.source: Theme.iconSettings
                    onClicked: pane.settingsRequested()
                }
            }

            EmptyState {
                anchors.fill: parent
                visible: AppController.connected && !AppController.twinsLoading && pane.projectCount === 0
                iconSource: Theme.iconTwin
                title: qsTr("No digital twins yet")
                text: qsTr("None of the online projects has a digital twin. Open an online project and create a "
                           + "digital twin from its current commit.")

                FilledButton {
                    text: qsTr("Create digital twin")
                    enabled: pane.available && !AppController.busy
                    icon.source: Theme.iconTwin
                    onClicked: pane.createRequested()
                }
                Label {
                    width: 240
                    visible: !pane.available
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.Wrap
                    lineHeightMode: Text.FixedHeight
                    lineHeight: Theme.lineHeightBodySmall
                    font: Theme.typeBodySmall
                    color: Theme.textOnSurfaceVariant
                    text: qsTr("Open an online project to create a digital twin from it.")
                }
            }

            Label {
                anchors.centerIn: parent
                visible: AppController.connected && AppController.twinsLoading && pane.projectCount === 0
                text: qsTr("Loading digital twins…")
                color: Theme.textOnSurfaceVariant
            }
        }
    }
}
