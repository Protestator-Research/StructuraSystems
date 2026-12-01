import QtQuick
import QtQuick.Controls
import QtQuick.Controls.impl
import StructuraSystems

// Icon button with a tooltip that is also used as accessible name: 48 dp touch target, circular state layer
// (`containerSize`, 40 dp by default) around the icon, secondary container while checked.
ToolButton {
    id: control

    property url iconSource
    property string tip
    property int iconSize: Theme.iconSize
    /** Diameter of the visible container / state layer. */
    property int containerSize: 40
    /** Optional fill and outline of the container (the insert button between two cards uses an outlined circle). */
    property color containerFill: "transparent"
    property color containerOutline: "transparent"
    /** Icon colour while enabled and unchecked; checked buttons use the primary colour. */
    property color contentColor: Theme.textOnSurfaceVariant
    /** Exposes the checked state to assistive technology (the button is not checkable, `checked` is bound). */
    property bool toggle: false

    icon.source: iconSource
    icon.width: iconSize
    icon.height: iconSize
    implicitWidth: 48
    implicitHeight: 48
    padding: 0
    hoverEnabled: true
    Keys.onReturnPressed: event => { control.click(); event.accepted = true }
    Keys.onEnterPressed: event => { control.click(); event.accepted = true }

    background: Item {
        Rectangle {
            id: circle
            anchors.centerIn: parent
            width: control.containerSize
            height: control.containerSize
            radius: height / 2
            color: control.checked ? Theme.secondaryContainer : control.containerFill
            border.width: control.containerOutline.a > 0 ? 1 : 0
            border.color: control.enabled ? control.containerOutline : Theme.disabledContainer

            StateLayer {
                color: control.checked ? Theme.textOnSecondaryContainer : control.contentColor
                hovered: control.enabled && control.hovered
                pressed: control.enabled && control.down
                focused: control.enabled && control.visualFocus
            }
            FocusRing { active: control.visualFocus }
        }
    }

    contentItem: IconLabel {
        icon: control.icon
        display: AbstractButton.IconOnly
        defaultIconColor: !control.enabled ? Theme.disabledContent : control.checked ? Theme.primary : control.contentColor
        color: defaultIconColor
    }

    Accessible.name: tip
    Accessible.checkable: toggle
    Accessible.checked: checked
    ToolTip.visible: hovered && tip.length > 0
    ToolTip.text: tip
    ToolTip.delay: Theme.tooltipDelay
}
