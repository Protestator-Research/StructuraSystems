import QtQuick
import QtQuick.Controls.impl
import StructuraSystems

// Monochrome symbol icon. The PNGs are white glyphs; IconImage tints them with `color` via the alpha channel.
// The tint defaults to the muted content colour; set `color` to the content colour of the surface the icon sits on
// (a Theme.textOnX role). The icons are not meant to be shown in their original colours.
IconImage {
    id: control

    property int size: Theme.iconSize

    color: Theme.textOnSurfaceVariant
    sourceSize: Qt.size(size, size)
    width: size
    height: size
}
