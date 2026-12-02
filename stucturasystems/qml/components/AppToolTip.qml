import QtQuick
import QtQuick.Controls
import StructuraSystems

// Tooltip with the Material Design 3 plain-tooltip look, for places that declare a ToolTip object themselves.
// (The attached ToolTip.text / ToolTip.visible properties share one instance, which Main.qml restyles with the same parts.)
ToolTip {
    id: control

    delay: Theme.tooltipDelay
    width: Math.min(implicitWidth, Theme.tooltipMaxWidth)
    topPadding: Theme.spacingXs
    bottomPadding: Theme.spacingXs
    leftPadding: Theme.spacingS
    rightPadding: Theme.spacingS
    background: TooltipSurface { }
    contentItem: TooltipLabel { tip: control }
}
