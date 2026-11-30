import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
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

    readonly property color _textColor: highlighted ? Theme.onPrimaryContainer : Theme.textPrimary
    readonly property color _subTextColor: highlighted ? Theme.onPrimaryContainer : Theme.textSecondary

    implicitWidth: 200
    implicitHeight: Math.max(88, contentItem.implicitHeight + topPadding + bottomPadding)
    padding: 16
    hoverEnabled: true
    focusPolicy: Qt.StrongFocus
    activeFocusOnTab: true

    Accessible.role: Accessible.Button
    Accessible.name: title
    Accessible.description: description

    // Space is handled by the button itself.
    Keys.onReturnPressed: control.clicked()
    Keys.onEnterPressed: control.clicked()

    HoverHandler { cursorShape: Qt.PointingHandCursor }

    background: Rectangle {
        radius: Theme.cardRadius
        color: control.highlighted ? Theme.primaryContainer : Theme.card
        border.width: control.visualFocus ? 2 : 1
        border.color: control.visualFocus ? Theme.accent
                                          : control.highlighted ? Theme.primaryContainer : Theme.outline

        Rectangle {
            anchors.fill: parent
            radius: parent.radius
            color: control._textColor
            opacity: control.down ? 0.12 : control.hovered ? 0.06 : 0
            Behavior on opacity { NumberAnimation { duration: 100 } }
        }
    }

    contentItem: RowLayout {
        spacing: 14

        Rectangle {
            Layout.alignment: Qt.AlignTop
            implicitWidth: 44
            implicitHeight: 44
            radius: 12
            color: control.highlighted ? Theme.card : Theme.indicator

            Icon {
                anchors.centerIn: parent
                size: 26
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
                font.pixelSize: 15
                font.weight: Font.Medium
                color: control._textColor
            }
            Label {
                Layout.fillWidth: true
                text: control.description
                wrapMode: Text.Wrap
                maximumLineCount: 3
                elide: Text.ElideRight
                font.pixelSize: 12
                color: control._subTextColor
            }
        }
    }
}
