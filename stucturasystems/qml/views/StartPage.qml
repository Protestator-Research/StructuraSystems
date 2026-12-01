pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Start page shown while no document is open: quick actions, the Quickstart and the recent projects.
// It opens no dialogs itself, it only reports what the user wants.
Item {
    id: page

    signal openFolderRequested()
    signal openFilesRequested()
    signal newProjectRequested()

    // Values of RecentProjectsModel::Kind. The role arrives as an int and the ahead-of-time compiler does not compare it with the
    // enum, so the rows compare against these constants.
    readonly property int kindFolder: 0
    readonly property int kindFile: 1
    readonly property int kindOnline: 2

    readonly property real margin: width < 600 ? 16 : 32
    readonly property real contentWidth: Math.max(0, Math.min(Theme.cardMaxWidth, width - 2 * margin))
    readonly property int columns: contentWidth >= 840 ? 4 : contentWidth >= 480 ? 2 : 1
    readonly property bool showDates: contentWidth >= 520

    Rectangle {
        anchors.fill: parent
        color: Theme.surface
    }

    Flickable {
        id: flick

        anchors.fill: parent
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        contentWidth: width
        contentHeight: content.implicitHeight + 2 * 40
        ScrollBar.vertical: ScrollBar { }

        ColumnLayout {
            id: content

            x: (flick.width - width) / 2
            y: 40
            width: page.contentWidth
            spacing: Theme.spacingXl

            // ---------------------------------------------------------- header
            RowLayout {
                Layout.fillWidth: true
                spacing: Theme.spacingL

                Rectangle {
                    Layout.alignment: Qt.AlignTop
                    implicitWidth: 64
                    implicitHeight: 64
                    radius: Theme.shapeLarge
                    color: Theme.secondaryContainer

                    // The app logo is not a symbol and keeps its own colours.
                    Image {
                        anchors.centerIn: parent
                        width: 40
                        height: 40
                        sourceSize: Qt.size(80, 80)
                        fillMode: Image.PreserveAspectFit
                        smooth: true
                        mipmap: true
                        // Same variant as AppController::setWindowIconDark() picks.
                        source: Theme.dark ? "qrc:/appicon/app-icon-dark.png" : "qrc:/appicon/app-icon-light.png"
                    }
                }
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2

                    Label {
                        Layout.fillWidth: true
                        text: qsTr("Structura Systems")
                        wrapMode: Text.Wrap
                        lineHeightMode: Text.FixedHeight
                        lineHeight: Theme.lineHeightHeadlineMedium
                        font: Theme.typeHeadlineMedium
                        color: Theme.textOnSurface
                    }
                    Label {
                        Layout.fillWidth: true
                        text: qsTr("Model systems with SysML v2 — locally or together on a server.")
                        wrapMode: Text.Wrap
                        lineHeightMode: Text.FixedHeight
                        lineHeight: Theme.lineHeightBodyMedium
                        color: Theme.textOnSurface
                    }
                    Label {
                        Layout.fillWidth: true
                        text: qsTr("Version %1").arg(Qt.application.version)
                        font: Theme.typeBodySmall
                        color: Theme.textOnSurfaceVariant
                    }
                }
            }

            // ---------------------------------------------------------- start
            ColumnLayout {
                Layout.fillWidth: true
                spacing: Theme.spacingM

                Label {
                    Layout.fillWidth: true
                    text: qsTr("Start")
                    font: Theme.typeTitleMedium
                    color: Theme.textOnSurface
                }

                GridLayout {
                    Layout.fillWidth: true
                    columns: page.columns
                    columnSpacing: Theme.spacingM
                    rowSpacing: Theme.spacingM
                    uniformCellWidths: true
                    uniformCellHeights: true

                    ActionCard {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        iconSource: Theme.iconFolder
                        title: qsTr("Open folder")
                        description: qsTr("Work on all projects of a folder. Ctrl+O")
                        onClicked: page.openFolderRequested()
                    }
                    ActionCard {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        iconSource: Theme.iconFiles
                        title: qsTr("Open files")
                        description: qsTr("Open single project files. Ctrl+Shift+O")
                        onClicked: page.openFilesRequested()
                    }
                    ActionCard {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        iconSource: Theme.iconNewProject
                        title: qsTr("New project")
                        description: qsTr("Start an empty project. Ctrl+N")
                        onClicked: page.newProjectRequested()
                    }
                    ActionCard {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        highlighted: true
                        iconSource: Theme.iconQuickstart
                        title: qsTr("Quickstart")
                        description: qsTr("Learn the basics in five minutes.")
                        onClicked: AppController.openQuickstart()
                    }
                }
            }

            // ---------------------------------------------------------- recent projects
            ColumnLayout {
                Layout.fillWidth: true
                spacing: Theme.spacingM

                RowLayout {
                    Layout.fillWidth: true

                    Label {
                        Layout.fillWidth: true
                        text: qsTr("Recent projects")
                        font: Theme.typeTitleMedium
                        color: Theme.textOnSurface
                    }
                    TextButton {
                        visible: AppController.recentProjects.count > 0
                        text: qsTr("Clear list")
                        onClicked: AppController.recentProjects.clear()
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: AppController.recentProjects.count > 0 ? rows.implicitHeight : placeholder.implicitHeight + 48
                    radius: Theme.shapeMedium
                    color: Theme.surface
                    border.width: 1
                    border.color: Theme.outlineVariant
                    clip: true

                    Label {
                        id: placeholder

                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.margins: Theme.spacingL
                        visible: AppController.recentProjects.count === 0
                        horizontalAlignment: Text.AlignHCenter
                        wrapMode: Text.Wrap
                        lineHeightMode: Text.FixedHeight
                        lineHeight: Theme.lineHeightBodyMedium
                        text: qsTr("Projects you open will appear here.")
                        color: Theme.textOnSurfaceVariant
                    }

                    ColumnLayout {
                        id: rows

                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: parent.top
                        spacing: 0

                        Repeater {
                            model: AppController.recentProjects

                            delegate: ItemDelegate {
                                id: row

                                required property int index
                                required property int kind
                                required property string title
                                required property string subtitle
                                required property date lastOpened

                                readonly property bool online: kind === page.kindOnline

                                Layout.fillWidth: true
                                implicitHeight: 72
                                enabled: !AppController.busy
                                hoverEnabled: true
                                focusPolicy: Qt.StrongFocus
                                leftPadding: Theme.spacingL
                                rightPadding: Theme.spacingS

                                Accessible.name: qsTr("%1, %2").arg(title).arg(subtitle)

                                onClicked: AppController.openRecent(index)
                                Keys.onReturnPressed: AppController.openRecent(index)
                                Keys.onEnterPressed: AppController.openRecent(index)

                                HoverHandler { cursorShape: Qt.PointingHandCursor }

                                // A plain rectangle instead of the Material background, which would draw its ripple as a circle as wide as the row.
                                // The first and last row follow the rounded corners of the card.
                                background: Rectangle {
                                    topLeftRadius: row.index === 0 ? Theme.shapeMedium : 0
                                    topRightRadius: row.index === 0 ? Theme.shapeMedium : 0
                                    bottomLeftRadius: row.index === AppController.recentProjects.count - 1 ? Theme.shapeMedium : 0
                                    bottomRightRadius: row.index === AppController.recentProjects.count - 1 ? Theme.shapeMedium : 0
                                    color: "transparent"

                                    StateLayer {
                                        color: Theme.textOnSurface
                                        hovered: row.hovered
                                        pressed: row.down
                                        focused: row.visualFocus
                                        topLeftRadius: parent.topLeftRadius
                                        topRightRadius: parent.topRightRadius
                                        bottomLeftRadius: parent.bottomLeftRadius
                                        bottomRightRadius: parent.bottomRightRadius
                                    }
                                    FocusRing { active: row.visualFocus; inset: true; shapeRadius: 0 }
                                }

                                Rectangle {
                                    anchors.top: parent.top
                                    anchors.left: parent.left
                                    anchors.right: parent.right
                                    height: 1
                                    visible: row.index > 0
                                    color: Theme.outlineVariant
                                }

                                contentItem: RowLayout {
                                    spacing: Theme.spacingL

                                    Icon {
                                        color: row.enabled ? Theme.textOnSurface : Theme.disabledContent
                                        source: row.kind === page.kindFolder ? Theme.iconFolder
                                                : row.kind === page.kindFile ? Theme.iconProject
                                                                                        : Theme.iconOnlineProject
                                    }
                                    ColumnLayout {
                                        Layout.fillWidth: true
                                        spacing: 0

                                        Label {
                                            Layout.fillWidth: true
                                            text: row.title
                                            elide: Text.ElideRight
                                            font: Theme.typeBodyLarge
                                            color: row.enabled ? Theme.textOnSurface : Theme.disabledContent
                                        }
                                        RowLayout {
                                            Layout.fillWidth: true
                                            spacing: Theme.spacingS

                                            Label {
                                                visible: row.online
                                                text: qsTr("Online")
                                                font: Theme.typeLabelMedium
                                                color: row.enabled ? Theme.primary : Theme.disabledContent
                                            }
                                            Label {
                                                Layout.fillWidth: true
                                                text: row.subtitle
                                                elide: Text.ElideMiddle
                                                font: Theme.typeBodyMedium
                                                color: row.enabled ? Theme.textOnSurfaceVariant : Theme.disabledContent
                                            }
                                        }
                                    }
                                    Label {
                                        visible: page.showDates
                                        text: Theme.formatCommitDate(row.lastOpened)
                                        font: Theme.typeBodySmall
                                        color: row.enabled ? Theme.textOnSurfaceVariant : Theme.disabledContent
                                    }
                                    IconToolButton {
                                        id: removeButton

                                        // Stays focusable while invisible, so keyboard users can reach it.
                                        opacity: row.hovered || hovered || visualFocus || row.visualFocus ? 1 : 0
                                        iconSource: Theme.iconClose
                                        tip: qsTr("Remove from list")
                                        onClicked: AppController.recentProjects.remove(row.index)
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
