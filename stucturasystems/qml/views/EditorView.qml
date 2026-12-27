pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import StructuraSystems

// Scrollable list of element cards of one document plus the "New element" button.
Item {
    id: view

    property DocumentModel document
    /** The hits of the find widget of this side; the cards mark them. Null without a search. */
    property DocumentSearchModel search
    /** No editing while a background job (commit, upload, parse) works on the same elements, an older commit is shown or the document is read-only. */
    readonly property bool locked: AppController.busy || (document !== null && (document.detached || document.readOnly))
    readonly property int sideMargin: Theme.spacingXl

    /** Whether the outline panel is shown. */
    property bool outlineOpen: false
    property int _pendingEditRow: -1
    property int _flashRow: -1
    property int _scrollRow: -1
    property int _scrollTries: 0
    property real _lastItemY: NaN
    property real _lastContentY: NaN
    /** The row whose current search hit is to be shown once its card is in place, else -1. */
    property int _revealRow: -1
    /** The row the last search hit was shown in; stepping to another hit in the same row only makes the hit visible. */
    property int _revealedRow: -1
    /** Height at the top of the view that something floats over (the find widget); revealed rows and hits are kept below it. */
    property real topInset: 0
    /** The first row the user sees; the search starts there. */
    readonly property int firstVisibleRow: Math.max(0, list.indexAt(list.contentX + 1, list.contentY + 1))

    onDocumentChanged: resetReveal()

    // The room for the find widget is part of the bounds of the list, so nothing is scrolled out of bounds to get below it.
    // Opening or closing the widget does not move the content: a list that is at its top bound would follow the new bound
    // when the room grows, so the position is put back (it is within the new bounds then). Only if the widget is closed
    // while the list is scrolled into the room it had, the list has to move to its smaller bounds (a Flickable does not
    // correct a position beyond its bounds by itself, it would stay there until the next flick).
    onTopInsetChanged: {
        const y = list.contentY
        list.topMargin = Theme.spacingS + topInset
        list.contentY = Math.max(y, list.originY - list.topMargin)
    }

    /**
     * Scrolls to the card of the given row and highlights it for a moment. The cards have different heights that are
     * only known once their delegates exist, so the view is positioned again until the target stopped moving.
     */
    function scrollToRow(row) {
        _revealRow = -1
        if (!document || row < 0 || row >= document.count)
            return
        _scrollRow = row
        _scrollTries = 0
        _lastItemY = NaN
        _lastContentY = NaN
        _positionRow()
        scrollTimer.restart()
        _flashRow = row
        flashTimer.restart()
    }

    /**
     * Shows the current hit of the search, which is in the given row. Another row than the last one is scrolled to and
     * flashed like a jump from the table of contents; then, and for a hit in the same row, the hit itself is made visible
     * (a long card is taller than the view). Waits for the card if its delegate does not exist yet.
     */
    function revealHit(row) {
        if (!document || row < 0 || row >= document.count)
            return
        if (row !== _revealedRow || !list.itemAtIndex(row))
            scrollToRow(row)
        _revealedRow = row
        _revealRow = row
        // While the view is still moving to the card, the end of the move shows the hit.
        if (!scrollTimer.running)
            _showHit()
    }

    /** Forgets the row of the last hit (the search was closed or the document changed). */
    function resetReveal() {
        _revealRow = -1
        _revealedRow = -1
    }

    // The card of a row, null while its delegate does not exist. (The card is the first child of the delegate.)
    function _cardAt(row) {
        const item = list.itemAtIndex(row)
        return item && item.children.length > 0 ? item.children[0] as ElementCard : null
    }

    function _showHit() {
        if (_revealRow < 0 || scrollTimer.running || !search || search.currentRow !== _revealRow)
            return
        const card = _cardAt(_revealRow)
        if (!card)
            return
        card.showSearchHit()
        _ensureVisible()
    }

    // Scrolls the list so that the current hit of the revealed row is in the view, with some room around it.
    function _ensureVisible() {
        if (_revealRow < 0 || !search || search.currentRow !== _revealRow)
            return
        const card = _cardAt(_revealRow)
        const rect = card ? card.searchHitRect(list.contentItem) : null
        if (!rect)
            return
        const margin = 48
        const visibleHeight = list.height - Theme.spacingL
        // The top of the view is covered by the find widget, the hit is kept below it.
        const inset = topInset
        let target = list.contentY
        if (rect.height + 2 * margin > visibleHeight - inset || rect.y - margin < target + inset)
            target = rect.y - margin - inset
        else if (rect.y + rect.height + margin > target + visibleHeight)
            target = rect.y + rect.height + margin - visibleHeight
        const maxY = list.originY + list.contentHeight + list.bottomMargin - list.height
        target = Math.max(list.originY - list.topMargin, Math.min(target, maxY))
        if (target !== list.contentY)
            list.contentY = target
    }

    // Puts the card at the top of the view with a small gap.
    function _positionRow() {
        list.positionViewAtIndex(_scrollRow, ListView.Beginning)
        // The card goes below the find widget, as far as the bounds of the list (which include the room for it) allow.
        list.contentY = Math.max(list.originY - list.topMargin, list.contentY - topInset - (_scrollRow > 0 ? 8 : 0))
    }

    /** Inserts a new element and opens its card in edit mode. */
    function insertAndEdit(row, language) {
        if (!document || locked)
            return
        const before = document.count
        document.insertElement(row, language)
        if (document.count === before)
            return
        _pendingEditRow = row
        Qt.callLater(() => list.positionViewAtIndex(row, ListView.Contain))
    }

    Timer {
        id: scrollTimer
        interval: 40
        repeat: true
        onTriggered: {
            const item = list.itemAtIndex(view._scrollRow)
            const stable = !!item && item.y === view._lastItemY && list.contentY === view._lastContentY
            if (stable || view._scrollTries >= 15 || view._scrollRow >= list.count) {
                stop()
                view._scrollRow = -1
                // The flash is shown only once the card is in place.
                if (stable)
                    flashTimer.restart()
                // The card is in place: show the search hit in it.
                view._showHit()
                return
            }
            view._scrollTries++
            view._lastItemY = item ? item.y : NaN
            view._positionRow()
            view._lastContentY = list.contentY
        }
    }

    Timer {
        id: flashTimer
        interval: 1600
        onTriggered: view._flashRow = -1
    }

    ListView {
        id: list

        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.right: outlinePanel.visible ? outlinePanel.left : parent.right
        model: view.document
        clip: true
        topMargin: Theme.spacingS
        bottomMargin: fab.height + outlineButton.height + 3 * Theme.spacingL
        boundsBehavior: Flickable.StopAtBounds
        // Keeps cards (and an open editor with unsaved text) alive while they are scrolled out of view.
        cacheBuffer: 4000
        ScrollBar.vertical: ScrollBar { }

        header: Item {
            width: list.width
            height: topDivider.implicitHeight

            InsertDivider {
                id: topDivider
                x: Math.round((parent.width - width) / 2)
                width: Math.min(parent.width - 2 * view.sideMargin, Theme.cardMaxWidth)
                locked: view.locked
                onInsertRequested: language => view.insertAndEdit(0, language)
            }
        }

        delegate: Item {
            id: delegate

            required property int index
            required property string language
            required property string body
            required property string headerTitle
            required property string headerAuthor
            required property int problemCount
            required property ElementTreeModel elementTree
            required property int elementCount
            required property var continuedPackages
            required property var problemMarks
            required property var mermaidInfo

            width: list.width
            height: card.implicitHeight + divider.implicitHeight

            ElementCard {
                id: card

                x: Math.round((parent.width - width) / 2)
                width: Math.min(parent.width - 2 * view.sideMargin, Theme.cardMaxWidth)
                row: delegate.index
                language: delegate.language
                body: delegate.body
                headerTitle: delegate.headerTitle
                headerAuthor: delegate.headerAuthor
                problemCount: delegate.problemCount
                elementTree: delegate.elementTree
                elementCount: delegate.elementCount
                continuedPackages: delegate.continuedPackages
                problemMarks: delegate.problemMarks
                mermaidInfo: delegate.mermaidInfo
                document: view.document
                search: view.search
                tableOfContents: view.document ? view.document.tableOfContents : []
                first: delegate.index === 0
                last: delegate.index === list.count - 1
                locked: view.locked
                flash: view._flashRow === delegate.index

                onCommitRequested: (text, language) => {
                    if (!view.document || view.locked)
                        return
                    if (language !== delegate.language)
                        view.document.setLanguage(delegate.index, language)
                    if (text !== delegate.body)
                        view.document.setBody(delegate.index, text)
                }
                onMoveRequested: target => {
                    if (view.document && !view.locked)
                        view.document.moveRow(delegate.index, target)
                }
                onInsertRequested: (targetRow, language) => view.insertAndEdit(targetRow, language)
                onDeleteRequested: deleteDialog.openFor(delegate.index)
                onTocEntryActivated: row => view.scrollToRow(row)
                onSearchHitShown: view._ensureVisible()
            }

            InsertDivider {
                id: divider
                anchors.top: card.bottom
                x: card.x
                width: card.width
                locked: view.locked
                onInsertRequested: language => view.insertAndEdit(delegate.index + 1, language)
            }

            Component.onCompleted: {
                if (view._pendingEditRow === delegate.index) {
                    view._pendingEditRow = -1
                    card.startEdit()
                }
            }
        }
    }

    // ---------------------------------------------------------------- outline
    OutlinePanel {
        id: outlinePanel

        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.right: parent.right
        width: Math.min(320, Math.round(view.width * 0.5))
        visible: view.outlineOpen && view.document !== null
        outline: view.document ? view.document.outline : null
        onNodeActivated: row => view.scrollToRow(row)
        onCloseRequested: {
            view.outlineOpen = false
            outlineButton.forceActiveFocus()
        }
    }

    Label {
        anchors.centerIn: list
        visible: view.document !== null && view.document.count === 0
        text: qsTr("This document is empty. Use \"New element\" to add content.")
        color: Theme.textOnSurfaceVariant
    }

    // ---------------------------------------------------------------- outline button
    // Opens or closes the outline panel; sits above the extended FAB.
    IconToolButton {
        id: outlineButton

        anchors.right: fab.right
        anchors.bottom: fab.top
        anchors.bottomMargin: Theme.spacingS
        enabled: view.document !== null
        iconSource: Theme.iconProject
        tip: view.outlineOpen ? qsTr("Hide the document outline") : qsTr("Show the document outline")
        toggle: true
        checked: view.outlineOpen
        containerFill: Theme.surface
        containerOutline: Theme.outlineVariant
        onClicked: {
            view.outlineOpen = !view.outlineOpen
            if (view.outlineOpen)
                Qt.callLater(outlinePanel.focusTree)
        }
    }

    // ---------------------------------------------------------------- extended FAB
    ExtendedFab {
        id: fab

        anchors.right: list.right
        anchors.bottom: parent.bottom
        anchors.margins: Theme.spacingL
        text: qsTr("New element")
        enabled: view.document !== null && !view.locked
        iconSource: Theme.iconAdd
        ToolTip.visible: hovered
        ToolTip.text: qsTr("Append a new element to the document")
        ToolTip.delay: Theme.tooltipDelay

        onClicked: fabMenu.popup(fab, fab.width - fabMenu.implicitWidth, -fabMenu.implicitHeight - 4)

        LanguageMenu {
            id: fabMenu
            onLanguageSelected: language => {
                if (view.document)
                    view.insertAndEdit(view.document.count, language)
            }
        }
    }

    // ---------------------------------------------------------------- delete confirmation
    AppDialog {
        id: deleteDialog

        property int row: -1

        function openFor(index) {
            row = index
            open()
        }

        width: 400
        title: qsTr("Delete element?")
        footer: DialogFooter {
            TextButton {
                text: qsTr("Cancel")
                onClicked: deleteDialog.reject()
            }
            TextButton {
                text: qsTr("Delete")
                destructive: true
                onClicked: deleteDialog.accept()
            }
        }

        Label {
            text: qsTr("The element will be removed from the document. This cannot be undone.")
            wrapMode: Text.Wrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodyMedium
            width: deleteDialog.availableWidth
        }
        onAccepted: {
            if (view.document && !view.locked)
                view.document.removeElement(row)
        }
    }
}
