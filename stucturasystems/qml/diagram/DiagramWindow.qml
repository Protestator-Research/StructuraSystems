pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import StructuraSystems

// The diagram editor of one document in a window of its own (opened from its tab with "Open in own window").
// Closes itself when its document is closed; "Show as tab" puts it back beside the document in the main window.
ApplicationWindow {
    id: window

    /** The DocumentModel the generated code is written into. */
    property QtObject document: null
    /** Element id of the block shown and edited; empty = the document's generated block. */
    property string blockElementId: ""

    /** Emitted when the window was closed; the main window destroys it then. */
    signal finished
    /** "Show as tab" was clicked: the main window shows the editor in a tab (the window closes). */
    signal dockRequested

    width: 1200
    height: 800
    minimumWidth: 820
    minimumHeight: 520
    title: editor.title
    color: Theme.surface

    Material.theme: Theme.materialTheme
    Material.primary: Theme.primary
    Material.accent: Theme.accent
    Material.background: Theme.surface

    onClosing: window.finished()

    Shortcut {
        sequences: [StandardKey.Close]
        onActivated: window.close()
    }

    DiagramEditorView {
        id: editor

        anchors.fill: parent
        inWindow: true
        document: window.document
        blockElementId: window.blockElementId
        onCloseRequested: window.close()
        onMoveRequested: {
            window.dockRequested()
            window.close()
        }
    }
}
