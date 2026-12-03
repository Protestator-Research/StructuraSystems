import QtQuick
import StructuraSystems

// Keyboard focus indicator shared by all custom controls: a ring in the secondary colour that follows the corner shape of
// the parent. Bind `active` to `visualFocus`. Where an ancestor clips (list rows, tabs) set `inset` to draw it inside.
Rectangle {
    id: ring

    property bool active: false
    property bool inset: false
    /** Corner radius of the shape the ring surrounds; defaults to the radius of the parent rectangle. */
    property real shapeRadius: (parent as Rectangle) ? (parent as Rectangle).radius : 0

    // Distance of the outer edge of the ring from the shape.
    readonly property real _grow: inset ? 0 : Theme.focusRingOffset + Theme.focusRingWidth

    z: 100
    visible: active
    anchors.fill: parent
    anchors.margins: -_grow
    color: "transparent"
    radius: shapeRadius + _grow
    border.width: Theme.focusRingWidth
    border.color: Theme.secondary
}
