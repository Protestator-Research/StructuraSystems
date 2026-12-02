import QtQuick
import StructuraSystems

// Filled button: the ONE primary action of a view, pane or empty state. (Other buttons: TonalButton, TextButton.)
// Button.highlighted always paints white text on the light accent of the dark theme, so the colours come from the roles.
ButtonBase {
    /** Error-coloured variant for the confirmation of destructive actions. */
    property bool destructive: false
    /** False turns the button into a plain text button (for actions that are only primary in some states). */
    property bool filled: true

    containerColor: !filled ? "transparent" : destructive ? Theme.error : Theme.primary
    contentColor: !filled ? (destructive ? Theme.error : Theme.primary)
                          : destructive ? Theme.textOnError : Theme.textOnPrimary
}
