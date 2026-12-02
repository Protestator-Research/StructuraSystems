import QtQuick
import QtQuick.Controls
import QtQuick.Controls.impl
import StructuraSystems

// Shared look of FilledButton, TonalButton and TextButton (do not use directly): fully rounded 40 dp container inside a
// 48 dp touch target, M3 state layer in the content colour, disabled container and content derived from on-surface.
Button {
    id: control

    /** Fill of the enabled button; transparent for a text button. */
    property color containerColor: "transparent"
    /** Colour of label and icon on the container. */
    property color contentColor: Theme.primary

    readonly property bool _hasIcon: icon.source.toString().length > 0

    implicitHeight: 48
    topInset: Theme.spacingXs
    bottomInset: Theme.spacingXs
    leftPadding: containerColor.a > 0 ? (_hasIcon ? Theme.spacingL : Theme.spacingXl) : Theme.spacingM
    rightPadding: containerColor.a > 0 ? Theme.spacingXl : Theme.spacingM
    topPadding: 0
    bottomPadding: 0
    spacing: Theme.spacingS
    hoverEnabled: true
    Keys.onReturnPressed: event => { control.click(); event.accepted = true }
    Keys.onEnterPressed: event => { control.click(); event.accepted = true }
    font: Theme.typeLabelLarge
    icon.width: Theme.iconSizeSmall
    icon.height: Theme.iconSizeSmall

    background: Rectangle {
        implicitWidth: 64
        radius: height / 2
        color: control.containerColor.a > 0 && !control.enabled ? Theme.disabledContainer
                                                                : control.containerColor

        StateLayer {
            color: control.contentColor
            hovered: control.enabled && control.hovered
            pressed: control.enabled && control.down
            focused: control.enabled && control.visualFocus
        }
        FocusRing { active: control.visualFocus }
    }

    contentItem: IconLabel {
        spacing: control.spacing
        mirrored: control.mirrored
        display: control.display
        icon: control.icon
        text: control.text
        font: control.font
        defaultIconColor: control.enabled ? control.contentColor : Theme.disabledContent
        color: defaultIconColor
    }
}
