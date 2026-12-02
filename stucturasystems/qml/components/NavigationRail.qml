import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import StructuraSystems

// Material navigation rail with the three destinations; the active one stays marked while the side panel is closed.
Pane {
    id: control

    /** Index of the selected destination: 0 explorer, 1 online, 2 digital twins. */
    property int currentIndex: 0

    /** Whether the digital twins destination is shown; hidden in release builds. */
    property bool twinsVisible: true

    signal destinationClicked(int index)

    implicitWidth: Theme.railWidth
    padding: 0
    topPadding: Theme.spacingS
    bottomPadding: Theme.spacingS
    Material.background: Theme.surfaceContainer

    ColumnLayout {
        anchors.fill: parent
        spacing: Theme.spacingXs

        NavRailItem {
            Layout.fillWidth: true
            text: qsTr("Explorer")
            iconSource: Theme.iconFolder
            selectedIconSource: Theme.iconFolderFilled
            selected: control.currentIndex === 0
            onClicked: control.destinationClicked(0)
        }
        NavRailItem {
            Layout.fillWidth: true
            text: qsTr("Online")
            iconSource: Theme.iconCloud
            selectedIconSource: Theme.iconCloudFilled
            selected: control.currentIndex === 1
            onClicked: control.destinationClicked(1)
        }
        NavRailItem {
            Layout.fillWidth: true
            visible: control.twinsVisible
            text: qsTr("Twins")
            iconSource: Theme.iconTwin
            selectedIconSource: Theme.iconTwinFilled
            selected: control.currentIndex === 2
            onClicked: control.destinationClicked(2)
        }
        Item { Layout.fillHeight: true }
    }

    Rectangle {
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: 1
        color: Theme.outlineVariant
    }
}
