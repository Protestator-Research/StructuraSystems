import QtQuick
import QtQuick.Controls
import StructuraSystems

// Thin gap between two cards. A small "+" button appears on hover and opens the language menu.
Item {
    id: control

    property bool locked: false

    signal insertRequested(string language)

    implicitHeight: 28

    HoverHandler {
        id: hover
        enabled: !control.locked
    }

    readonly property bool active: !locked && (hover.hovered || menu.visible || button.activeFocus)

    Rectangle {
        anchors.verticalCenter: parent.verticalCenter
        anchors.left: parent.left
        anchors.right: parent.right
        height: 1
        color: Theme.primary
        opacity: control.active ? 0.5 : 0
        Behavior on opacity { NumberAnimation { duration: Theme.durationShort3; easing.type: Easing.BezierSpline; easing.bezierCurve: Theme.easingStandard } }
    }

    // 48 dp touch target with a 24 dp visual. It only takes pointer input while the "+" is shown (containmentMask), so it
    // never swallows clicks on the neighbouring cards; it stays focusable for the keyboard.
    IconToolButton {
        id: button

        anchors.centerIn: parent
        enabled: !control.locked
        // Keyboard users reach the button with Tab; a mouse click does not give it the focus, so the divider
        // does not stay shown after the menu was closed.
        focusPolicy: Qt.TabFocus
        opacity: control.active ? 1 : 0
        iconSource: Theme.iconAdd
        iconSize: Theme.iconSizeSmall
        containerSize: 24
        containerFill: Theme.surfaceContainerLow
        containerOutline: Theme.outline
        tip: qsTr("Insert element here")
        containmentMask: QtObject {
            function contains(point: point): bool {
                return control.active
            }
        }
        Behavior on opacity { NumberAnimation { duration: Theme.durationShort3; easing.type: Easing.BezierSpline; easing.bezierCurve: Theme.easingStandard } }

        onClicked: menu.popup(button, 0, button.height)
    }

    LanguageMenu {
        id: menu
        onLanguageSelected: language => control.insertRequested(language)
    }
}
