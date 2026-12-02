import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Thin bar at the bottom of the window.
Pane {
    id: bar

    property int elementCount: -1

    implicitHeight: 28
    padding: 0
    leftPadding: Theme.spacingM
    rightPadding: Theme.spacingM
    background: Rectangle {
        color: Theme.surfaceContainer
        Rectangle {
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 1
            color: Theme.outlineVariant
        }
    }

    contentItem: RowLayout {
        spacing: Theme.spacingL

        Label {
            Layout.fillWidth: true
            text: AppController.statusText
            elide: Text.ElideRight
            font: Theme.typeBodySmall
            color: Theme.textOnSurfaceVariant
        }
        ProgressBar {
            Layout.preferredWidth: 120
            Layout.preferredHeight: 4
            visible: AppController.busy
            indeterminate: true
        }
        // The standard library is loaded in the background (from the start of the application): the step and how far it is.
        Label {
            visible: AppController.libraryWarmUp.loading
            text: AppController.libraryWarmUp.status
            font: Theme.typeBodySmall
            color: Theme.textOnSurfaceVariant
        }
        ProgressBar {
            Layout.preferredWidth: 120
            Layout.preferredHeight: 4
            visible: AppController.libraryWarmUp.loading
            from: 0
            to: 1
            value: AppController.libraryWarmUp.progress
        }
        Label {
            visible: bar.elementCount >= 0
            text: bar.elementCount === 1 ? qsTr("1 element") : qsTr("%1 elements").arg(bar.elementCount)
            font: Theme.typeBodySmall
            color: Theme.textOnSurfaceVariant
        }
        Row {
            spacing: Theme.spacingS
            Rectangle {
                anchors.verticalCenter: parent.verticalCenter
                width: 8
                height: 8
                radius: Theme.shapeExtraSmall
                color: AppController.connected ? Theme.success : Theme.textOnSurfaceVariant
            }
            Label {
                anchors.verticalCenter: parent.verticalCenter
                text: AppController.connected ? qsTr("Connected") : qsTr("Offline")
                font: Theme.typeBodySmall
                color: Theme.textOnSurfaceVariant
            }
        }
    }
}
