import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import StructuraSystems

// Base of all dialogs: centred in the window, modal, on the Surface Container High role.
// (The window sets Material.background, which every Popup would otherwise inherit.)
Dialog {
    parent: Overlay.overlay
    anchors.centerIn: Overlay.overlay
    modal: true
    Material.background: Theme.surfaceContainerHigh
}
