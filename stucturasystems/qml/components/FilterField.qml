import QtQuick
import QtQuick.Controls
import StructuraSystems

// Text field for filtering a list: leading search icon, trailing clear button while there is text.
// (Qt's SearchField is built around a suggestion popup, which a plain filter does not need.)
TextField {
    id: control

    // Icon 24 at 12 from the edge, text 16 after the icon.
    leftPadding: Theme.spacingM + Theme.iconSize + Theme.spacingL
    rightPadding: clearButton.visible ? Theme.spacingM + Theme.iconSize + Theme.spacingS : Theme.spacingL
    selectByMouse: true
    selectionColor: Theme.primary
    selectedTextColor: Theme.textOnPrimary
    Accessible.name: placeholderText
    Keys.onEscapePressed: text = ""

    Icon {
        x: Theme.spacingM
        anchors.verticalCenter: parent.verticalCenter
        source: Theme.iconSearch
        color: Theme.textOnSurfaceVariant
    }

    IconToolButton {
        id: clearButton

        anchors.right: parent.right
        anchors.rightMargin: Theme.spacingXs
        anchors.verticalCenter: parent.verticalCenter
        visible: control.text.length > 0
        iconSource: Theme.iconClose
        iconSize: Theme.iconSizeSmall
        tip: qsTr("Clear")
        onClicked: control.text = ""
    }
}
