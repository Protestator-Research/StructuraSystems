pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import StructuraSystems

// Material segmented button group. Single selection, individual segments can be disabled.
Item {
    id: control

    property var model: []
    property int currentIndex: 0
    /** Indexes of segments that cannot be selected. */
    property var disabledIndexes: []

    signal activated(int index)

    implicitWidth: row.implicitWidth
    // 40 dp visual inside a 48 dp touch target.
    implicitHeight: 48

    Row {
        id: row
        height: parent.height
        // Neighbouring segments share their 1 px border.
        spacing: -1

        Repeater {
            model: control.model

            AbstractButton {
                id: segment

                required property int index
                required property var modelData
                readonly property bool selected: control.currentIndex === index
                readonly property color _content: !enabled ? Theme.disabledContent
                                                  : selected ? Theme.textOnSecondaryContainer : Theme.textOnSurface

                height: row.height
                topInset: Theme.spacingXs
                bottomInset: Theme.spacingXs
                // Room for the check mark is reserved so that the width does not change with the selection.
                implicitWidth: Math.max(48, label.implicitWidth + Theme.iconSizeSmall + Theme.spacingS) + 2 * Theme.spacingM
                enabled: control.disabledIndexes.indexOf(index) < 0
                hoverEnabled: true
                text: modelData
                Accessible.role: Accessible.RadioButton
                Accessible.name: text
                Accessible.checkable: true
                Accessible.checked: selected
                Keys.onReturnPressed: event => { segment.click(); event.accepted = true }
                Keys.onEnterPressed: event => { segment.click(); event.accepted = true }
                onClicked: {
                    control.currentIndex = index
                    control.activated(index)
                }

                background: Rectangle {
                    color: segment.selected ? Theme.secondaryContainer : "transparent"
                    border.width: 1
                    border.color: segment.enabled ? Theme.outline : Theme.disabledContainer
                    topLeftRadius: segment.index === 0 ? height / 2 : 0
                    bottomLeftRadius: segment.index === 0 ? height / 2 : 0
                    topRightRadius: segment.index === control.model.length - 1 ? height / 2 : 0
                    bottomRightRadius: segment.index === control.model.length - 1 ? height / 2 : 0
                    Behavior on color { ColorAnimation { duration: Theme.durationShort3; easing.type: Easing.BezierSpline; easing.bezierCurve: Theme.easingStandard } }

                    StateLayer {
                        color: segment._content
                        hovered: segment.enabled && segment.hovered
                        pressed: segment.enabled && segment.pressed
                        focused: segment.enabled && segment.visualFocus
                        topLeftRadius: parent.topLeftRadius
                        bottomLeftRadius: parent.bottomLeftRadius
                        topRightRadius: parent.topRightRadius
                        bottomRightRadius: parent.bottomRightRadius
                    }
                    FocusRing {
                        active: segment.visualFocus
                        inset: true
                        // Follows the shape of the segment: round on the outer side of the first and the last one.
                        shapeRadius: 0
                        topLeftRadius: parent.topLeftRadius
                        bottomLeftRadius: parent.bottomLeftRadius
                        topRightRadius: parent.topRightRadius
                        bottomRightRadius: parent.bottomRightRadius
                    }
                }
                contentItem: Item {

                    Row {
                        anchors.centerIn: parent
                        spacing: Theme.spacingS

                        Icon {
                            visible: segment.selected
                            anchors.verticalCenter: parent.verticalCenter
                            size: Theme.iconSizeSmall
                            color: segment._content
                            source: Theme.iconDone
                        }
                        Label {
                            id: label
                            anchors.verticalCenter: parent.verticalCenter
                            text: segment.text
                            font: Theme.typeLabelLarge
                            color: segment._content
                        }
                    }
                }
            }
        }
    }
}
