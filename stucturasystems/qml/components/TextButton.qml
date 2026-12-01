import QtQuick
import StructuraSystems

// Text button: the default for everything that is not the primary action, and for all dialog actions.
ButtonBase {
    /** Error colour for the confirmation of a destructive action. */
    property bool destructive: false

    contentColor: destructive ? Theme.error : Theme.primary
}
