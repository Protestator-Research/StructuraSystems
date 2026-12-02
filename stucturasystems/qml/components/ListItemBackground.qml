import QtQuick
import StructuraSystems

// Background of list and tree rows: selected fill (secondary container) plus a state layer.
// Use as `background: ListItemBackground { }` inside an ItemDelegate or TreeViewDelegate; the row text then uses
// Theme.textOnSecondaryContainer while `highlighted`.
Rectangle {
    id: bg

    // The delegate this is the background of.
    readonly property var _row: parent
    // Rows of a list or tree never take the keyboard focus themselves (the view has it), so the view tells its current row:
    // bind to `view.activeFocus && ListView.isCurrentItem` (or the tree equivalent).
    property bool focused: false

    readonly property bool _focusVisible: focused || (_row !== null && _row.visualFocus === true)
    readonly property bool selected: _row !== null && _row.highlighted === true

    color: selected ? Theme.secondaryContainer : "transparent"

    StateLayer {
        color: bg.selected ? Theme.textOnSecondaryContainer : Theme.textOnSurface
        hovered: bg._row !== null && bg._row.hovered === true
        pressed: bg._row !== null && bg._row.down === true
        focused: bg._focusVisible
    }
    // Rows sit in clipped lists: the focus ring is drawn inside.
    FocusRing { active: bg._focusVisible; inset: true }
}
