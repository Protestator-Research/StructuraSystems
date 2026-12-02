import QtQuick
import StructuraSystems

// Hover, focus and pressed overlay (Material Design 3 state layer). Place it in the background of a control, above the
// container and below the content, and bind the three flags to the control. `color` is the content colour of the
// control: Qt's built-in ripple has a fixed colour and cannot follow it. The radius follows the parent.
Rectangle {
    id: layer

    property bool hovered: false
    property bool pressed: false
    property bool focused: false

    anchors.fill: parent
    radius: (parent as Rectangle) ? (parent as Rectangle).radius : 0
    color: Theme.textOnSurface
    opacity: pressed ? Theme.statePressed : focused ? Theme.stateFocus : hovered ? Theme.stateHover : 0

    Behavior on opacity {
        NumberAnimation {
            duration: Theme.durationShort2
            easing.type: Easing.BezierSpline
            easing.bezierCurve: Theme.easingStandard
        }
    }
}
