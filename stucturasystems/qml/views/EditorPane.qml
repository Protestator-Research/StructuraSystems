pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import StructuraSystems

// One side of the (optionally split) editor area: detached banner and the element list of one document.
FocusScope {
    id: pane

    property DocumentModel document
    /** Whether this side holds the current document of the application. */
    property bool active: true
    /** Whether the editor is split; only then the active side is marked. */
    property bool split: false

    /** Distance of the find widget from the top of the editor. */
    readonly property int findMargin: Theme.spacingS

    /** Emitted when the user works in this side, so it becomes the active one. */
    signal activationRequested()
    signal returnRequested()
    signal newBranchRequested()

    /** Whether the find widget of this side is open. */
    readonly property bool searchOpen: findWidget.shown

    function scrollToRow(row) {
        editor.scrollToRow(row)
    }

    /** The item that had the keyboard focus when the find widget was opened; Esc gives the focus back to it. */
    property Item _focusBeforeSearch: null

    /** Opens the find widget (Ctrl+F) and puts the keyboard focus into its field; @p initialText is searched for if it is not empty. */
    function openSearch(initialText) {
        const focused = pane.Window.activeFocusItem
        // Ctrl+F in the widget itself only goes back to its field with the text selected; its own selection is no new query.
        if (_insideFindWidget(focused))
            initialText = ""
        else
            _focusBeforeSearch = focused
        findWidget.open(initialText)
    }

    /** Closes the find widget of this side without any change of the focus (used for the side that was hidden). */
    function closeSearch() {
        _focusBeforeSearch = null
        findWidget.close()
    }

    function _insideFindWidget(item) {
        for (let parent = item; parent; parent = parent.parent) {
            if (parent === findWidget)
                return true
        }
        return false
    }

    function _restoreFocus() {
        const item = _focusBeforeSearch
        _focusBeforeSearch = null
        // A hidden side must not take the focus (the other side is the one the user works in).
        if (!pane.visible)
            return
        if (item && item.visible && item.enabled)
            item.forceActiveFocus()
        else
            pane.forceActiveFocus()
    }

    function _revealCurrent() {
        if (docSearch.currentRow >= 0)
            editor.revealHit(docSearch.currentRow)
    }

    function searchNext() {
        if (searchOpen)
            docSearch.next()
    }

    function searchPrevious() {
        if (searchOpen)
            docSearch.previous()
    }

    onActiveFocusChanged: {
        if (activeFocus)
            pane.activationRequested()
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 2
            visible: pane.split
            color: pane.active ? Theme.primary : "transparent"
        }

        DetachedBanner {
            Layout.fillWidth: true
            shown: pane.document !== null && pane.document.detached
            commitId: pane.document ? pane.document.commitId : ""
            branchName: pane.document ? pane.document.branchName : ""
            busy: AppController.busy
            onReturnRequested: {
                pane.activationRequested()
                pane.returnRequested()
            }
            onNewBranchRequested: {
                pane.activationRequested()
                pane.newBranchRequested()
            }
        }

        EditorView {
            id: editor

            Layout.fillWidth: true
            Layout.fillHeight: true
            document: pane.document
            search: docSearch
            topInset: findWidget.shown ? findWidget.height + 2 * pane.findMargin : 0
        }
    }

    // The find widget floats over the top right corner of the editor, it takes no room of the layout. It is above the
    // cards and takes the clicks and the wheel on itself; everything else of the editor stays usable.
    FindWidget {
        id: findWidget

        z: 10
        width: Math.min(440, pane.width - pane.findMargin - Theme.spacingXl)
        // Room on the right for the scroll bar of the list.
        x: pane.width - width - Theme.spacingXl
        y: editor.y + pane.findMargin + slide
        count: docSearch.count
        currentIndex: docSearch.currentIndex
        onNextRequested: docSearch.next()
        onPreviousRequested: docSearch.previous()
        // Pressing the widget (also its buttons, which do not take the focus) makes this side the active one.
        onActivated: pane.activationRequested()
        // The field is hidden by now; the keyboard focus goes back to where it was.
        onClosed: {
            navigateTimer.stop()
            editor.resetReveal()
            pane._restoreFocus()
        }
    }

    // The hits of the find widget in the document of this side. Without an open widget the query is empty, so nothing is
    // searched and the cards show no highlights.
    DocumentSearchModel {
        id: docSearch

        document: pane.document
        query: findWidget.shown ? findWidget.query : ""
        caseSensitive: findWidget.caseSensitive
        wholeWords: findWidget.wholeWords
        includeElements: findWidget.includeElements
        anchorRow: editor.firstVisibleRow
        // A step to another hit is shown at once; the first hit of a new query only when the user stopped typing.
        onNavigated: {
            navigateTimer.stop()
            pane._revealCurrent()
        }
        onQueryApplied: navigateTimer.restart()
    }

    Timer {
        id: navigateTimer

        interval: 200
        onTriggered: pane._revealCurrent()
    }

    // Passive handler: clicks without a focus change still activate the side, the element cards keep receiving them.
    TapHandler {
        gesturePolicy: TapHandler.DragThreshold
        grabPermissions: PointerHandler.TakeOverForbidden
        onTapped: pane.activationRequested()
    }
}
