import QtQuick
import StructuraSystems

// Container of a plain tooltip (Material Design 3): inverse surface, 4 dp radius, at least 24 dp high.
Rectangle {
    z: -1
    implicitHeight: 24
    color: Theme.inverseSurface
    radius: Theme.shapeExtraSmall
}
