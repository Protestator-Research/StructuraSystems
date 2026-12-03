import QtQuick
import QtQuick.Controls
import StructuraSystems

// One destination of the navigation rail: icon on a fully rounded active indicator with a label below (Material Design 3).
AbstractButton {
    id: control

    property url iconSource
    /** Filled variant shown while the destination is selected. */
    property url selectedIconSource
    property bool selected: false

    implicitWidth: Theme.railWidth
    implicitHeight: 64
    hoverEnabled: true
    focusPolicy: Qt.TabFocus

    Accessible.name: text
    Accessible.role: Accessible.PageTab
    Keys.onReturnPressed: event => { control.click(); event.accepted = true }
    Keys.onEnterPressed: event => { control.click(); event.accepted = true }
    ToolTip.visible: hovered
    ToolTip.text: text
    ToolTip.delay: Theme.tooltipDelay

    background: Item { }

    contentItem: Column {
        spacing: Theme.spacingXs

        Item {
            width: parent.width
            height: 32

            Rectangle {
                id: indicator
                anchors.centerIn: parent
                width: 56
                height: 32
                radius: height / 2
                color: control.selected ? Theme.secondaryContainer : "transparent"
                Behavior on color { ColorAnimation { duration: Theme.durationShort3; easing.type: Easing.BezierSpline; easing.bezierCurve: Theme.easingStandard } }

                StateLayer {
                    color: control.selected ? Theme.textOnSecondaryContainer : Theme.textOnSurface
                    hovered: control.enabled && control.hovered
                    pressed: control.enabled && control.down
                    focused: control.enabled && control.visualFocus
                }
                FocusRing { active: control.visualFocus }
            }
            Icon {
                anchors.centerIn: parent
                source: control.selected && control.selectedIconSource.toString().length > 0
                        ? control.selectedIconSource : control.iconSource
                color: !control.enabled ? Theme.disabledContent
                       : control.selected ? Theme.textOnSecondaryContainer : Theme.textOnSurfaceVariant
            }
        }
        Label {
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
            text: control.text
            font: Theme.typeLabelMedium
            color: !control.enabled ? Theme.disabledContent
                   : control.selected ? Theme.secondary : Theme.textOnSurfaceVariant
        }
    }
}
