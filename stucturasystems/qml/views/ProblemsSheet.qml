pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import StructuraSystems

// Collapsible bottom sheet that lists the problems found by the last parser run.
Pane {
    id: sheet

    property bool expanded: false
    readonly property int headerHeight: 48
    /** Height of the list below the header; can be changed by dragging the upper edge. */
    property int bodyHeight: 190
    readonly property int minBodyHeight: 96
    readonly property int maxBodyHeight: 420
    property bool resizing: false

    signal problemActivated(int row)

    /** Message as shown in the tooltip and copied: escaped line breaks of the parser become real ones. */
    function fullMessage(text) {
        return text.replace(/\\r\\n|\\n|\\r/g, "\n").replace(/\r\n?/g, "\n").trim()
    }

    /** Message for the list: one line, all whitespace and line breaks collapsed. */
    function singleLine(text) {
        return text.replace(/\\[nrt]/g, " ").replace(/\s+/g, " ").trim()
    }

    function copyText(text) {
        clipboard.text = text
        clipboard.selectAll()
        clipboard.copy()
        clipboard.text = ""
    }

    padding: 0
    implicitHeight: headerHeight + (expanded ? bodyHeight : 0) + 1
    clip: true
    Material.background: Theme.surfaceContainerLow

    Behavior on implicitHeight {
        enabled: !sheet.resizing
        NumberAnimation { duration: Theme.durationShort4; easing.type: Easing.BezierSpline; easing.bezierCurve: Theme.easingStandard }
    }

    Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: 1
        color: Theme.outlineVariant
    }

    // Hidden helper that puts text onto the clipboard.
    TextEdit {
        id: clipboard
        visible: false
    }

    // Drag handle on the upper edge
    MouseArea {
        id: grip

        property real startY
        property int startHeight

        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: 6
        z: 10
        enabled: sheet.expanded
        cursorShape: Qt.SizeVerCursor
        onPressed: mouse => {
            startY = mapToItem(null, mouse.x, mouse.y).y
            startHeight = sheet.bodyHeight
            sheet.resizing = true
        }
        onPositionChanged: mouse => {
            if (!pressed)
                return
            const delta = startY - mapToItem(null, mouse.x, mouse.y).y
            sheet.bodyHeight = Math.round(Math.max(sheet.minBodyHeight, Math.min(sheet.maxBodyHeight, startHeight + delta)))
        }
        onReleased: sheet.resizing = false
        onCanceled: sheet.resizing = false
    }

    // ---------------------------------------------------------------- header
    AbstractButton {
        id: header

        anchors.top: parent.top
        anchors.topMargin: 1
        anchors.left: parent.left
        anchors.right: parent.right
        height: sheet.headerHeight
        hoverEnabled: true
        onClicked: sheet.expanded = !sheet.expanded
        Keys.onReturnPressed: event => { header.click(); event.accepted = true }
        Keys.onEnterPressed: event => { header.click(); event.accepted = true }

        Accessible.name: qsTr("Problems")
        ToolTip.visible: hovered
        ToolTip.text: sheet.expanded ? qsTr("Collapse the problem list") : qsTr("Expand the problem list")
        ToolTip.delay: Theme.tooltipDelay

        background: Rectangle {
            color: "transparent"

            StateLayer {
                color: Theme.textOnSurface
                hovered: header.hovered
                pressed: header.down
                focused: header.visualFocus
            }
            FocusRing { active: header.visualFocus; inset: true }
        }
        contentItem: RowLayout {
            spacing: Theme.spacingS

            Item { Layout.preferredWidth: Theme.spacingS }
            Icon {
                size: Theme.iconSizeSmall
                color: AppController.problems.count > 0 ? Theme.warning : Theme.success
                source: AppController.problems.count > 0 ? Theme.iconWarning : Theme.iconCheck
            }
            Label {
                text: qsTr("Problems (%1)").arg(AppController.problems.count)
                font: Theme.typeTitleSmall
                color: Theme.textOnSurface
            }
            Item { Layout.fillWidth: true }
            Icon {
                size: Theme.iconSizeSmall
                source: sheet.expanded ? Theme.iconExpand : Theme.iconCollapse
            }
            Item { Layout.preferredWidth: Theme.spacingS }
        }
    }

    // ---------------------------------------------------------------- list
    ListView {
        id: list

        anchors.top: header.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        clip: true
        model: AppController.problems
        opacity: sheet.expanded ? 1 : 0
        boundsBehavior: Flickable.StopAtBounds
        // The delegate of the current row (untyped, its `row` is a required property of the delegate).
        readonly property var current: currentItem
        keyNavigationEnabled: true
        activeFocusOnTab: sheet.expanded
        // The focus ring is for the keyboard only: a mouse or touch press hides it until the next key or Tab.
        property bool keyboardFocus: false
        onActiveFocusChanged: {
            if (activeFocus) {
                keyboardFocus = true
                // Keyboard focus is always visible: without a current row the first one becomes current.
                if (currentIndex < 0 && count > 0)
                    currentIndex = 0
            }
        }
        Keys.onPressed: keyboardFocus = true
        TapHandler {
            acceptedButtons: Qt.AllButtons
            onPressedChanged: if (pressed) list.keyboardFocus = false
        }
        Keys.onReturnPressed: if (current) sheet.problemActivated(current.row)
        Keys.onEnterPressed: if (current) sheet.problemActivated(current.row)
        ScrollBar.vertical: ScrollBar { }
        Behavior on opacity { NumberAnimation { duration: Theme.durationShort4; easing.type: Easing.BezierSpline; easing.bezierCurve: Theme.easingStandard } }

        delegate: ItemDelegate {
            id: problem

            required property int index
            required property string message
            required property int line
            required property int column
            required property string documentTitle
            required property int row
            required property int severity

            width: ListView.view.width
            height: 56
            leftPadding: Theme.spacingL
            rightPadding: Theme.spacingL
            hoverEnabled: true
            background: ListItemBackground { focused: list.activeFocus && list.keyboardFocus && problem.ListView.isCurrentItem }
            onClicked: sheet.problemActivated(problem.row)

            TapHandler {
                acceptedButtons: Qt.RightButton
                onTapped: copyMenu.popup()
            }

            AppMenu {
                id: copyMenu

                MenuItem {
                    text: qsTr("Copy")
                    icon.source: Theme.iconCopy
                    onTriggered: sheet.copyText(sheet.fullMessage(problem.message))
                }
            }

            // Long messages are wrapped by the tooltip instead of producing one wider than the window.
            AppToolTip {
                visible: problem.hovered
                text: sheet.fullMessage(problem.message)
            }

            contentItem: RowLayout {
                spacing: Theme.spacingL
                Icon {
                    color: Theme.severityColor(problem.severity)
                    source: Theme.severityIcon(problem.severity)
                }
                Label {
                    Layout.fillWidth: true
                    text: sheet.singleLine(problem.message)
                    elide: Text.ElideRight
                    font: Theme.typeBodyLarge
                    color: Theme.textOnSurface
                }
                Label {
                    visible: problem.line >= 0
                    text: problem.column >= 0 ? qsTr("Line %1, column %2").arg(problem.line).arg(problem.column + 1)
                                              : qsTr("Line %1").arg(problem.line)
                    color: Theme.textOnSurfaceVariant
                    font: Theme.typeBodySmall
                }
            }
        }

        Label {
            anchors.centerIn: parent
            visible: AppController.problems.count === 0
            text: qsTr("No problems found. Press F5 to check the document.")
            color: Theme.textOnSurfaceVariant
        }
    }
}
