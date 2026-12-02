import QtQuick
import QtQuick.Layouts
import StructuraSystems

// Footer of a dialog with explicit button order: put TextButtons inside, the last one is the confirming action.
// Buttons are right aligned; with spread set the content is laid out from edge to edge, so an Item with
// Layout.fillWidth between the buttons can push the dismissing one to the left.
// (A DialogButtonBox cannot be used: the Material style makes all its buttons flat and orders them by role.)
Item {
    id: footer

    default property alias buttons: row.data
    property bool spread: false

    implicitWidth: row.implicitWidth + 2 * Theme.spacingXl
    implicitHeight: row.implicitHeight + Theme.spacingXl

    RowLayout {
        id: row

        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.leftMargin: Theme.spacingXl
        anchors.rightMargin: Theme.spacingXl
        anchors.bottomMargin: Theme.spacingXl
        spacing: Theme.spacingS

        Item {
            Layout.fillWidth: true
            visible: !footer.spread
        }
    }
}
