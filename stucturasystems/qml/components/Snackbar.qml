import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import StructuraSystems

// Bottom-center message bar. Messages are queued and shown one after the other.
Item {
    id: control

    /** Time a message stays visible in milliseconds. */
    property int interval: 4000
    readonly property bool shown: pane.opened

    signal detailsRequested(string details)

    property var _queue: []
    property int _level: 0
    property string _message
    property string _details

    implicitWidth: pane.width
    implicitHeight: pane.implicitHeight

    /** @param level 0 info, 1 success, 2 warning, 3 error (not visualised: the snackbar looks the same for all) */
    function show(level, message, details) {
        _queue.push({ level: level, message: message, details: details })
        if (!pane.opened && !gap.running)
            _showNext()
    }

    function dismiss() {
        if (!pane.opened)
            return
        pane.opened = false
        timer.stop()
        gap.start()
    }

    function _showNext() {
        if (_queue.length === 0)
            return
        const next = _queue.shift()
        _level = next.level
        _message = next.message
        _details = next.details
        pane.opened = true
        timer.restart()
    }

    Timer {
        id: timer
        interval: control.interval
        running: false
        onTriggered: control.dismiss()
    }

    // Short pause so that the fade out of one message finishes before the next one appears.
    Timer {
        id: gap
        interval: Theme.durationShort4 + 60
        onTriggered: control._showNext()
    }

    Pane {
        id: pane

        property bool opened: false

        anchors.horizontalCenter: parent.horizontalCenter
        width: Math.min(Math.max(implicitWidth, 320), 640)
        opacity: opened ? 1 : 0
        visible: opacity > 0
        y: opened ? 0 : 16
        padding: 0
        leftPadding: Theme.spacingL
        rightPadding: Theme.spacingS
        topPadding: 0
        bottomPadding: 0
        implicitHeight: Math.max(48, implicitContentHeight + topPadding + bottomPadding)
        Material.elevation: 6
        Material.roundedScale: Theme.shapeExtraSmall
        Material.background: Theme.inverseSurface
        // Child controls (close button, Details) inherit the inverse content colour.
        Material.foreground: Theme.textOnInverseSurface

        Behavior on opacity { NumberAnimation { duration: Theme.durationShort4; easing.type: Easing.BezierSpline; easing.bezierCurve: Theme.easingStandard } }
        Behavior on y { NumberAnimation { duration: Theme.durationShort4; easing.type: Easing.BezierSpline; easing.bezierCurve: Theme.easingStandard } }

        HoverHandler {
            id: hover
            onHoveredChanged: {
                if (pane.opened && !hovered)
                    timer.restart()
                else if (hovered)
                    timer.stop()
            }
        }

        contentItem: RowLayout {
            spacing: Theme.spacingM

            Label {
                Layout.fillWidth: true
                Layout.topMargin: Theme.spacingM
                Layout.bottomMargin: Theme.spacingM
                text: control._message
                wrapMode: Text.Wrap
                lineHeightMode: Text.FixedHeight
                lineHeight: Theme.lineHeightBodyMedium
                maximumLineCount: 3
                elide: Text.ElideRight
                font: Theme.typeBodyMedium
                color: Theme.textOnInverseSurface
            }
            TextButton {
                visible: control._details.length > 0
                text: qsTr("Details")
                contentColor: Theme.inversePrimary
                onClicked: {
                    control.detailsRequested(control._details)
                    control.dismiss()
                }
            }
            IconToolButton {
                iconSource: Theme.iconClose
                contentColor: Theme.textOnInverseSurface
                tip: qsTr("Dismiss")
                onClicked: control.dismiss()
            }
        }
    }
}
