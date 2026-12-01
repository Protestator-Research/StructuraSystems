pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Asks what to do with unsaved documents before the application quits.
AppDialog {
    id: dialog

    property bool hasLocal: false

    signal quitAccepted()

    function openDialog() {
        hasLocal = AppController.hasUnsavedLocalChanges()
        open()
    }

    function _finish(save) {
        if (save && !AppController.saveAllLocal())
            return // The error is reported by the controller; stay open so nothing is lost.
        close()
        quitAccepted()
        Qt.quit()
    }

    title: qsTr("Unsaved changes")
    width: 460

    ColumnLayout {
        anchors.fill: parent
        spacing: Theme.spacingM

        Label {
            Layout.fillWidth: true
            wrapMode: Text.Wrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodyMedium
            text: qsTr("These documents have changes that were not saved:")
        }

        Frame {
            Layout.fillWidth: true
            padding: Theme.spacingS

            ColumnLayout {
                anchors.fill: parent
                spacing: Theme.spacingS

                Repeater {
                    model: AppController.documents

                    RowLayout {
                        id: entry

                        required property string title
                        required property bool modified
                        required property var document

                        Layout.fillWidth: true
                        visible: modified
                        spacing: Theme.spacingS

                        Icon {
                            size: Theme.iconSizeSmall
                            source: entry.document && entry.document.isOnline ? Theme.iconOnlineProject : Theme.iconProject
                        }
                        Label {
                            Layout.fillWidth: true
                            text: entry.title
                            elide: Text.ElideRight
                            font: Theme.typeTitleSmall
                            color: Theme.textOnSurface
                        }
                        Label {
                            text: entry.document && entry.document.isOnline ? qsTr("online, needs a commit")
                                                                            : qsTr("local file")
                            font: Theme.typeBodySmall
                            color: Theme.textOnSurfaceVariant
                        }
                    }
                }
            }
        }

        Label {
            Layout.fillWidth: true
            wrapMode: Text.Wrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodySmall
            font: Theme.typeBodySmall
            color: Theme.textOnSurfaceVariant
            text: qsTr("Only local files can be saved here. Changes of online projects are kept on the server "
                       + "only after a commit, so they are lost when you quit.")
        }
    }

    footer: DialogFooter {
        spread: true

        TextButton {
            text: qsTr("Cancel")
            onClicked: dialog.reject()
        }
        Item { Layout.fillWidth: true }
        TextButton {
            text: qsTr("Discard && quit")
            destructive: true
            onClicked: dialog._finish(false)
        }
        TextButton {
            text: qsTr("Save all && quit")
            visible: dialog.hasLocal
            onClicked: dialog._finish(true)
        }
    }
}
