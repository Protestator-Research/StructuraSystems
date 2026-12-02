import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Material Design 3 chip (32 dp). Without a container colour it is an outlined assist chip, with one it is a tonal chip;
// pass a container role together with its matching textOn...Container role, never an alpha tint.
// Static chips only show information. Interactive chips are focusable, have a state layer and a 48 dp hit area.
AbstractButton {
    id: control

    property url leadingIcon
    property url trailingIcon
    property color containerColor: "transparent"
    property color contentColor: Theme.textOnSurface
    property bool interactive: false
    property int maximumLabelWidth: 240

    readonly property bool _outlined: containerColor.a === 0
    readonly property bool _hasLeading: leadingIcon.toString().length > 0
    readonly property bool _hasTrailing: trailingIcon.toString().length > 0

    implicitWidth: contentItem.implicitWidth + leftPadding + rightPadding
    implicitHeight: (interactive ? 48 : 32)
    topInset: interactive ? 8 : 0
    bottomInset: interactive ? 8 : 0
    topPadding: topInset
    bottomPadding: bottomInset
    leftPadding: _hasLeading ? Theme.spacingS : Theme.spacingL
    rightPadding: _hasTrailing ? Theme.spacingS : Theme.spacingL
    spacing: Theme.spacingS
    hoverEnabled: interactive
    focusPolicy: interactive ? Qt.TabFocus : Qt.NoFocus
    // Static chips do not take part in input at all: pointer events pass through to the row or card below them.
    containmentMask: QtObject {
        function contains(point: point): bool {
            return control.interactive
        }
    }
    Accessible.role: interactive ? Accessible.Button : Accessible.StaticText
    Accessible.name: text
    Keys.onReturnPressed: event => { control.click(); event.accepted = true }
    Keys.onEnterPressed: event => { control.click(); event.accepted = true }

    readonly property color _content: enabled ? contentColor : Theme.disabledContent

    background: Rectangle {
        radius: Theme.shapeSmall
        color: control._outlined || control.enabled ? control.containerColor : Theme.disabledContainer
        border.width: control._outlined ? 1 : 0
        border.color: control.enabled ? Theme.outlineVariant : Theme.disabledContainer

        StateLayer {
            visible: control.interactive
            color: control.contentColor
            hovered: control.enabled && control.hovered
            pressed: control.enabled && control.pressed
            focused: control.enabled && control.visualFocus
        }
        FocusRing { active: control.interactive && control.visualFocus }
    }

    contentItem: RowLayout {
        spacing: control.spacing

        Icon {
            visible: control._hasLeading
            size: Theme.iconSizeSmall
            color: control._content
            source: control.leadingIcon
        }
        Label {
            Layout.fillWidth: true
            Layout.maximumWidth: control.maximumLabelWidth
            text: control.text
            elide: Text.ElideRight
            font: Theme.typeLabelLarge
            color: control._content
        }
        Icon {
            visible: control._hasTrailing
            size: Theme.iconSizeSmall
            color: control._content
            source: control.trailingIcon
        }
    }
}
