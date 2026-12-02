import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import StructuraSystems

// Side panel "Explorer": projects of the local working folder.
Pane {
    id: pane

    signal openFolderRequested()
    signal openFilesRequested()
    signal newProjectRequested()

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
                text: qsTr("Explorer")
                font: Theme.typeTitleLarge
                color: Theme.textOnSurface
            }
            IconToolButton {
                iconSource: Theme.iconOpenFolder
                tip: qsTr("Open folder (Ctrl+O)")
                onClicked: pane.openFolderRequested()
            }
            IconToolButton {
                iconSource: Theme.iconFiles
                tip: qsTr("Open files (Ctrl+Shift+O)")
                onClicked: pane.openFilesRequested()
            }
            IconToolButton {
                iconSource: Theme.iconNewProject
                tip: qsTr("New project (Ctrl+N)")
                onClicked: pane.newProjectRequested()
            }
        }

        FilterField {
            id: search

            Layout.fillWidth: true
            Layout.margins: Theme.spacingM
            Layout.topMargin: Theme.spacingS
            Layout.bottomMargin: Theme.spacingS
            placeholderText: qsTr("Filter projects")
            visible: AppController.localProjects.count > 0
            onTextChanged: AppController.localProjectTree.filterText = text
            Keys.onDownPressed: list.focusFirst()
            onAccepted: list.focusFirst()

        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            ProjectTree {
                anchors.fill: parent
                id: list
                isOpenFunction: row => AppController.isLocalProjectOpen(row)
                onProjectActivated: row => AppController.openLocalProject(row)
                onDeleteRequested: (row, name) => deleteDialog.openFor(row, name)
                onLevelRequested: (path, level) => levelDialog.openFor(path, level)
            }

            Label {
                anchors.centerIn: parent
                visible: list.allFilteredOut
                text: qsTr("No matching projects")
                color: Theme.textOnSurfaceVariant
            }

            EmptyState {
                anchors.fill: parent
                visible: AppController.localProjects.count === 0
                iconSource: Theme.iconFolder
                title: qsTr("No projects yet")
                text: qsTr("Open a folder with .md, .sysml or .kerml files, or create a new project.")

                FilledButton {
                    text: qsTr("Open folder")
                    icon.source: Theme.iconOpenFolder
                    onClicked: pane.openFolderRequested()
                }
                TonalButton {
                    text: qsTr("New project")
                    icon.source: Theme.iconNewProject
                    onClicked: pane.newProjectRequested()
                }
            }
        }
    }

    LibraryLevelDialog { id: levelDialog }

    ConfirmDeleteDialog {
        id: deleteDialog
        onConfirmed: (row, name) => AppController.deleteLocalProject(row, name)
    }
}
