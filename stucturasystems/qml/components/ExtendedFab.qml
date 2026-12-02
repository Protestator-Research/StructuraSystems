import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Controls.Material.impl
import QtQuick.Layouts
import StructuraSystems

// Extended floating action button of Material Design 3: 56 dp high, icon and label, primary container colours.
AbstractButton {
    id: control

    property url iconSource

    implicitWidth: Math.max(80, contentItem.implicitWidth + leftPadding + rightPadding)
    implicitHeight: 56
    leftPadding: Theme.spacingL
    rightPadding: Theme.spacingL
    topPadding: 0
    bottomPadding: 0
    spacing: Theme.spacingS
    hoverEnabled: true
    Accessible.name: text
    Keys.onReturnPressed: event => { control.click(); event.accepted = true }
    Keys.onEnterPressed: event => { control.click(); event.accepted = true }

    background: Rectangle {
        radius: Theme.shapeLarge
        color: control.enabled ? Theme.primaryContainer : Theme.disabledContainer

        layer.enabled: control.enabled
        layer.effect: RoundedElevationEffect {
            elevation: 6
            roundedScale: Theme.shapeLarge
        }

        StateLayer {
            color: Theme.textOnPrimaryContainer
            hovered: control.enabled && control.hovered
            pressed: control.enabled && control.down
            focused: control.enabled && control.visualFocus
        }
    }

    // The ring is not part of the elevated background layer.
    FocusRing { active: control.visualFocus; shapeRadius: Theme.shapeLarge }

    contentItem: RowLayout {
        spacing: control.spacing

        Icon {
            size: Theme.iconSize
            color: control.enabled ? Theme.textOnPrimaryContainer : Theme.disabledContent
            source: control.iconSource
        }
        Label {
            text: control.text
            font: Theme.typeLabelLarge
            color: control.enabled ? Theme.textOnPrimaryContainer : Theme.disabledContent
        }
    }
}
