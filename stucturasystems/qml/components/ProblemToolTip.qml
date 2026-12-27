import QtQuick
import StructuraSystems

// Tooltip with the message of the error or warning under the mouse. Declare it as a child of the TextEdit/TextArea; it
// handles no clicks, so selecting and double-clicking the text keep working.
Item {
    id: root

    /** The TextEdit or TextArea that shows the text. */
    required property Item textItem
    /** The highlighter of that text, which knows the marked places. */
    required property SysMLHighlighter highlighter

    /** Rectangle of the marked character under the mouse, the anchor of the tooltip. */
    property rect _anchor
    property string message

    anchors.fill: parent

    function _update() {
        message = hover.hovered ? _messageAt(hover.point.position.x, hover.point.position.y) : ""
    }

    function _messageAt(x, y) {
        // positionAt returns the nearest cursor position; the character under the mouse starts there or one before.
        let position = textItem.positionAt(x, y)
        let start = textItem.positionToRectangle(position)
        if (x < start.x && position > 0) {
            position -= 1
            start = textItem.positionToRectangle(position)
        }
        if (y < start.y || y >= start.y + start.height)
            return ""
        const found = highlighter.problemAt(position)
        if (found !== "")
            _anchor = start
        return found
    }

    HoverHandler {
        id: hover

        onHoveredChanged: root._update()
        onPointChanged: root._update()
    }

    // The marks can change under a resting mouse.
    Connections {
        target: root.highlighter

        function onProblemLinesChanged() {
            root._update()
        }
    }

    AppToolTip {
        x: root._anchor.x
        y: root._anchor.y + root._anchor.height + Theme.spacingXs
        visible: root.message !== ""
        text: root.message
    }
}
