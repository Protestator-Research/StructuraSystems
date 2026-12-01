import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Clickable card with an icon, a title and a one-line description. Enter, Return and Space activate it.
AbstractButton {
    id: control

    property url iconSource
    property string title
    property string description
    /** Emphasised look for the card that should catch the eye (e.g. the Quickstart). */
    property bool highlighted: false

    readonly property color _textColor: highlighted ? Theme.textOnPrimaryContainer : Theme.textOnSurface
    readonly property color _subTextColor: highlighted ? Theme.textOnPrimaryContainer : Theme.textOnSurfaceVariant

    implicitWidth: 200
    implicitHeight: Math.max(88, contentItem.implicitHeight + topPadding + bottomPadding)
    padding: Theme.spacingL
    hoverEnabled: true
    focusPolicy: Qt.StrongFocus
    activeFocusOnTab: true

    Accessible.role: Accessible.Button
    Accessible.name: title
    Accessible.description: description

    // Space is handled by the button itself.
    Keys.onReturnPressed: event => { control.click(); event.accepted = true }
    Keys.onEnterPressed: event => { control.click(); event.accepted = true }

    HoverHandler { cursorShape: Qt.PointingHandCursor }

    background: Rectangle {
        radius: Theme.shapeMedium
        // Outlined card; the highlighted one is a plain container without border.
        color: control.highlighted ? Theme.primaryContainer : Theme.surface
        border.width: control.highlighted ? 0 : 1
        border.color: Theme.outlineVariant

        StateLayer {
            color: control._textColor
            hovered: control.hovered
            pressed: control.down
            focused: control.visualFocus
        }
        FocusRing { active: control.visualFocus }
    }

    contentItem: RowLayout {
        spacing: Theme.spacingL

        Rectangle {
            Layout.alignment: Qt.AlignTop
            implicitWidth: 44
            implicitHeight: 44
            radius: Theme.shapeMedium
            color: control.highlighted ? Theme.primary : Theme.secondaryContainer

            Icon {
                anchors.centerIn: parent
                color: control.highlighted ? Theme.textOnPrimary : Theme.textOnSecondaryContainer
                source: control.iconSource
            }
        }
        ColumnLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignVCenter
            spacing: 2

            Label {
                Layout.fillWidth: true
                text: control.title
                wrapMode: Text.Wrap
                lineHeightMode: Text.FixedHeight
                lineHeight: Theme.lineHeightTitleMedium
                font: Theme.typeTitleMedium
                color: control._textColor
            }
            Label {
                Layout.fillWidth: true
                text: control.description
                wrapMode: Text.Wrap
                lineHeightMode: Text.FixedHeight
                lineHeight: Theme.lineHeightBodySmall
                maximumLineCount: 3
                elide: Text.ElideRight
                font: Theme.typeBodySmall
                color: control._subTextColor
            }
        }
    }
}
