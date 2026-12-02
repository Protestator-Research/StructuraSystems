import QtQuick
import QtQuick.Controls
import StructuraSystems

// Shows the technical details of a message in selectable text.
AppDialog {
    id: dialog

    property string details

    title: qsTr("Details")
    width: Math.min(640, (Overlay.overlay ? Overlay.overlay.width : 640) - 48)
    height: Math.min(420, (Overlay.overlay ? Overlay.overlay.height : 420) - 48)

    contentItem: ScrollView {
        TextArea {
            id: text
            readOnly: true
            selectByMouse: true
            selectionColor: Theme.primary
            selectedTextColor: Theme.textOnPrimary
            wrapMode: TextEdit.Wrap
            text: dialog.details
            font: Theme.typeCodeSmall
            background: null
        }
    }

    footer: DialogFooter {
        TextButton {
            text: qsTr("Copy")
            onClicked: {
                text.selectAll()
                text.copy()
                text.deselect()
            }
        }
        TextButton {
            text: qsTr("Close")
            onClicked: dialog.close()
        }
    }
}
