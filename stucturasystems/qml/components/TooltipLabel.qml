import QtQuick
import StructuraSystems

// Text of a plain tooltip. `tip` is the ToolTip that shows it.
Text {
    property var tip

    text: tip ? tip.text : ""
    font: Theme.typeBodySmall
    color: Theme.textOnInverseSurface
    wrapMode: Text.Wrap
    lineHeightMode: Text.FixedHeight
    lineHeight: Theme.lineHeightBodySmall
}
