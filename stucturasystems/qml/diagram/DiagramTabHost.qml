pragma ComponentBehavior: Bound

import QtQuick
import StructuraSystems

// The diagram editors shown in tabs of the main window, beside their document (split view). Each editor keeps its state
// while another tab is shown; DiagramTabBar shows their tabs. "Open in own window" hands an editor over to a DiagramWindow.
Item {
    id: host

    /** The DiagramEditorView of each tab, in the order of the tabs. */
    property var views: []
    /** Index of the tab shown, -1 = none (the documents are shown as usual). */
    property int current: -1
    /** The document shown in the main window: another one hides the diagram (its tab stays). */
    property QtObject currentDocument: null
    readonly property bool shown: current >= 0 && current < views.length

    /** A tab was shown: the main window shows its document beside it. */
    signal shownFor(QtObject document)
    /** "Open in own window" was clicked in a tab (the tab is closed). */
    signal windowRequested(QtObject document, string blockElementId)

    function indexOf(document, blockElementId) {
        for (let i = 0; i < views.length; ++i)
            if (views[i].document === document && views[i].blockElementId === blockElementId)
                return i
        return -1
    }

    /** Shows the editor of the document (block) in its tab, a new tab if there is none. */
    function open(document, blockElementId) {
        if (document === null)
            return
        let index = indexOf(document, blockElementId)
        if (index < 0) {
            const view = viewComponent.createObject(host, { document: document, blockElementId: blockElementId })
            view.closeRequested.connect(() => host.close(host.views.indexOf(view)))
            view.moveRequested.connect(() => host.detach(host.views.indexOf(view)))
            views = views.concat([view])
            index = views.length - 1
        }
        show(index)
    }

    function show(index) {
        if (index < 0 || index >= views.length)
            return
        current = index
        shownFor(views[index].document)
    }

    function close(index) {
        if (index < 0 || index >= views.length)
            return
        const view = views[index]
        const rest = views.slice()
        rest.splice(index, 1)
        if (current === index)
            current = -1
        else if (current > index)
            current--
        views = rest
        Qt.callLater(() => view.destroy())
    }

    function detach(index) {
        if (index < 0 || index >= views.length)
            return
        const view = views[index]
        windowRequested(view.document, view.blockElementId)
        close(index)
    }

    function closeAll() {
        for (let i = views.length - 1; i >= 0; --i)
            close(i)
    }

    onCurrentDocumentChanged: {
        if (shown && views[current].document !== currentDocument)
            current = -1
    }

    Component {
        id: viewComponent

        DiagramEditorView {
            id: view
            anchors.fill: parent
            visible: host.views[host.current] === view
        }
    }
}
