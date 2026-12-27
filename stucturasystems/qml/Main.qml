pragma ComponentBehavior: Bound

import QtCore
import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Dialogs
import QtQuick.Layouts
import StructuraSystems

ApplicationWindow {
    id: root

    readonly property DocumentModel doc: AppController.currentDocument
    readonly property bool busy: AppController.busy
    readonly property bool canSave: doc !== null && doc.isLocalFile && !busy
    readonly property bool canParse: doc !== null && !busy
    readonly property bool canCommit: doc !== null && doc.isOnline && AppController.currentDocumentReachable && !busy && !doc.detached
    readonly property bool isOnlineDoc: doc !== null && doc.isOnline
    readonly property bool canUpload: doc !== null && !doc.isOnline && !doc.readOnly && AppController.connected && !busy

    /** 0 explorer, 1 online, 2 digital twins */
    property int destination: 0
    property bool panelOpen: true
    /** Whether the user wants the history panel; it is only shown for online documents. */
    property bool historyOpen: false
    readonly property bool historyVisible: historyOpen && isOnlineDoc
    /** Narrow windows start without side panel; it can still be opened by hand. */
    readonly property bool compact: width < 1100
    property bool _restored: false

    /** Width of the side panel, adjustable by dragging its right edge. */
    property real panelWidth: Theme.panelWidth
    readonly property real panelMinWidth: 240
    readonly property real panelMaxWidth: Math.max(panelMinWidth, Math.min(600, width * 0.45))
    readonly property real effectivePanelWidth: clampPanelWidth(panelWidth)
    property bool panelResizing: false

    // Split editor: root.doc (the current document) is always the document of the active side.
    /** The document on the inactive side, null while the editor is not split. */
    property DocumentModel otherDoc: null
    /** 0 left, 1 right */
    property int activePane: 0
    readonly property bool splitOpen: otherDoc !== null
    // The documents shown on both sides. They are set by _syncPanes() only once a change is complete, so a side never
    // shows an intermediate document (that would rebuild its editor and drop the focus of the clicked card).
    property DocumentModel leftDoc: null
    property DocumentModel rightDoc: null
    property bool forceClose: false

    function clampPanelWidth(w) {
        return Math.max(panelMinWidth, Math.min(panelMaxWidth, w))
    }

    function _syncPanes() {
        leftDoc = activePane === 0 ? doc : otherDoc
        rightDoc = activePane === 1 ? doc : otherDoc
    }

    function closeSplit() {
        otherDoc = null
        activePane = 0
        _syncPanes()
    }

    // The other document may have been closed (and deleted) or became the current one.
    function validateSplit() {
        if (otherDoc === null)
            return
        if (otherDoc === doc || AppController.documents.indexOfDocument(otherDoc) < 0)
            closeSplit()
    }

    function activatePane(pane) {
        if (!splitOpen || pane === activePane)
            return
        const newActive = otherDoc
        const newIndex = AppController.documents.indexOfDocument(newActive)
        if (newIndex < 0) {
            closeSplit()
            return
        }
        otherDoc = doc
        activePane = pane
        AppController.currentIndex = newIndex
    }

    // Shows the tab on the other side of the editor; the current document stays where it is.
    function openToSide(index) {
        const target = AppController.documents.at(index)
        if (!target || target === doc)
            return
        if (splitOpen) {
            otherDoc = target
            _syncPanes()
        } else {
            otherDoc = doc
            activePane = 1
            AppController.currentIndex = index
        }
    }

    // Makes the tab the current document; the tab of the inactive side switches the side.
    function showTab(index) {
        const target = AppController.documents.at(index)
        if (!target || target === doc)
            return
        if (splitOpen && target === otherDoc)
            activatePane(1 - activePane)
        else
            AppController.currentIndex = index
    }

    function toggleSplit() {
        if (splitOpen) {
            closeSplit()
            return
        }
        const count = AppController.documents.count
        if (count < 2 || doc === null)
            return
        openToSide((AppController.currentIndex + 1) % count)
    }

    /**
     * Shows the document on the given side (0 left, 1 right) and makes that side the active one, like dropping a tab
     * there. The document that was on that side moves to the other side if the dropped one came from there.
     */
    function placeDocument(document, side) {
        const index = AppController.documents.indexOfDocument(document)
        if (index < 0)
            return
        const sideDoc = side === 0 ? leftDoc : rightDoc
        const opposite = side === 0 ? rightDoc : leftDoc
        if (sideDoc === document) {
            activatePane(side)
            return
        }
        let keep
        if (splitOpen)
            keep = opposite === document ? sideDoc : opposite
        else if (document !== doc)
            keep = doc
        else {
            // The only visible document moves to a side; the other side shows the next tab.
            const count = AppController.documents.count
            if (count < 2)
                return
            keep = AppController.documents.at((index + 1) % count)
        }
        if (!keep || keep === document)
            return
        otherDoc = keep
        activePane = side
        if (document === doc)
            _syncPanes()
        else
            AppController.currentIndex = index  // the change of the current document updates both sides
    }

    // ---- dragging a tab onto a side of the editor
    /** The document of the tab being dragged, null while no tab is dragged. */
    property DocumentModel draggedDoc: null
    property string draggedTitle: ""

    function beginTabDrag(document, title, scenePos) {
        draggedDoc = document
        draggedTitle = title
        moveTabDrag(scenePos)
    }

    function moveTabDrag(scenePos) {
        tabDragGhost.x = scenePos.x - tabDragGhost.width / 2
        tabDragGhost.y = scenePos.y - tabDragGhost.height / 2
    }

    function endTabDrag() {
        if (draggedDoc !== null)
            tabDragGhost.Drag.drop()
        draggedDoc = null
        draggedTitle = ""
    }

    function requestClose(index, title, modified) {
        if (index < 0 || busy)
            return
        if (modified)
            closeDialog.openFor(index, title)
        else
            AppController.closeDocument(index)
    }

    // The content of the document is replaced by branch switch and checkout, so unsaved changes need a confirmation.
    function requestSwitchBranch(branchId, branchName) {
        if (doc && doc.modified)
            discardDialog.openFor(qsTr("Discard changes and switch?"),
                                  qsTr("\"%1\" has uncommitted changes. They will be lost if you switch to branch %2.")
                                      .arg(doc.title).arg(branchName),
                                  qsTr("Discard and switch"), () => AppController.switchBranch(branchId))
        else
            AppController.switchBranch(branchId)
    }

    function requestCheckout(commitId) {
        if (doc && doc.modified)
            discardDialog.openFor(qsTr("Discard changes and open commit?"),
                                  qsTr("\"%1\" has uncommitted changes. They will be lost if you open the commit %2.")
                                      .arg(doc.title).arg(commitId.substring(0, 8)),
                                  qsTr("Discard and open"), () => AppController.checkoutCommit(commitId))
        else
            AppController.checkoutCommit(commitId)
    }

    function openFolder() {
        folderDialog.open()
    }

    function openFiles() {
        fileDialog.open()
    }

    function newProject(preferOnline) {
        newProjectDialog.openNew(preferOnline)
    }

    function saveCurrent() {
        if (canSave)
            AppController.saveCurrent()
    }

    function parseCurrent() {
        if (canParse)
            AppController.parseCurrent()
    }

    /** The editor side of the current document. */
    function activeEditorPane() {
        return activePane === 0 ? leftPane : rightPane
    }

    /** Opens the find widget of the active editor side. A single-line selection in the focused text becomes the query. */
    function openSearch() {
        if (doc === null)
            return
        const selected = activeFocusItem ? activeFocusItem.selectedText : undefined
        // Only a selection of one line (no line break of any kind) becomes the query.
        const initial = typeof selected === "string" && selected.length > 0 && selected.length <= 120 && !/[\n\r\u2028\u2029]/.test(selected) ? selected : ""
        activeEditorPane().openSearch(initial)
    }

    function toggleTheme() {
        AppController.settings.themeMode = Theme.dark ? 1 : 2
        AppController.settings.save()
    }

    function confirmRemoveUsage(usageId, usedProjectName) {
        removeUsageDialog.usageDocument = root.doc
        removeUsageDialog.openForUsage(usageId, usedProjectName, root.doc ? root.doc.title : "")
    }

    function editRemote(remoteId) {
        const remote = AppController.settings.remotes.get(remoteId)
        if (remote.remoteId === undefined)
            return
        remoteDialog.openForEdit(remote.remoteId, remote.name, remote.serverPath, remote.username, remote.rememberPassword)
    }

    function selectDestination(index) {
        if (index === 2 && !AppController.digitalTwinsEnabled)
            return
        if (destination === index && panelOpen) {
            panelOpen = false
        } else {
            destination = index
            panelOpen = true
        }
    }

    function _onScreen(px, py) {
        for (const screen of Qt.application.screens) {
            if (px >= screen.virtualX && px < screen.virtualX + screen.width
                    && py >= screen.virtualY && py < screen.virtualY + screen.height)
                return true
        }
        return false
    }

    function _restoreState() {
        // Limit the saved size to a single screen. A saved size that nearly fills the
        // screen is a maximized geometry that leaked into the normal geometry.
        let screenW = Screen.width
        let screenH = Screen.height
        if (windowState.hasPosition) {
            const screens = Qt.application.screens
            for (let i = 0; i < screens.length; ++i) {
                const s = screens[i]
                const px = windowState.x + 48
                const py = windowState.y + 48
                if (px >= s.virtualX && px < s.virtualX + s.width
                        && py >= s.virtualY && py < s.virtualY + s.height) {
                    screenW = s.width
                    screenH = s.height
                    break
                }
            }
        }
        let w = windowState.width
        let h = windowState.height
        let fillsScreen = false
        if (screenW > 0 && screenH > 0 && w >= 0.95 * screenW && h >= 0.9 * screenH) {
            fillsScreen = true
            w = defaultWidth
            h = defaultHeight
            windowState.width = defaultWidth
            windowState.height = defaultHeight
            windowState.hasPosition = false
            windowState.maximized = true
        }
        if (screenW > 0)
            w = Math.min(w, screenW)
        if (screenH > 0)
            h = Math.min(h, screenH)
        width = Math.max(minimumWidth, w)
        height = Math.max(minimumHeight, h)
        if (!fillsScreen && windowState.hasPosition && _onScreen(windowState.x + 48, windowState.y + 48)) {
            x = windowState.x
            y = windowState.y
        }
        destination = Math.max(0, Math.min(AppController.digitalTwinsEnabled ? 2 : 1, windowState.destination))
        // The settings can choose the start view (1 = local projects, 2 = online projects) instead of the last used one.
        const startView = AppController.settings.startView
        if (startView === 1 || startView === 2)
            destination = startView - 1
        problemsSheet.bodyHeight = Math.max(problemsSheet.minBodyHeight,
                                            Math.min(problemsSheet.maxBodyHeight, windowState.problemsHeight))
        // A chosen start view opens the panel, otherwise it would not be visible if the panel was closed last time.
        panelOpen = (startView > 0 || windowState.panelOpen) && !compact
        historyOpen = windowState.historyOpen
        panelWidth = clampPanelWidth(windowState.panelWidth)
        if (windowState.maximized || fillsScreen)
            visibility = Window.Maximized
        _restored = true
        Qt.callLater(root._autoConnect)
    }

    // Connects to the backend when the Online destination is active (the checks are made by AppController).
    function _autoConnect() {
        if (_restored && destination === 1)
            AppController.autoConnectToBackend()
    }

    // Only the geometry of the normal (not maximized) window is remembered.
    // Storing is deferred: on maximize the size changes before the visibility does.
    function _storeGeometry() {
        if (_restored)
            storeTimer.restart()
    }

    function _commitGeometry() {
        if (!_restored || visibility !== Window.Windowed)
            return
        windowState.x = x
        windowState.y = y
        windowState.width = width
        windowState.height = height
        windowState.hasPosition = true
    }

    Timer {
        id: storeTimer

        interval: 250
        onTriggered: root._commitGeometry()
    }

    onXChanged: _storeGeometry()
    onYChanged: _storeGeometry()
    onWidthChanged: _storeGeometry()
    onHeightChanged: _storeGeometry()
    onVisibilityChanged: visibility => {
        if (visibility === Window.Maximized || visibility === Window.FullScreen)
            storeTimer.stop()
        if (_restored && (visibility === Window.Windowed || visibility === Window.Maximized))
            windowState.maximized = visibility === Window.Maximized
    }
    onCompactChanged: {
        if (_restored)
            panelOpen = !compact
    }
    // A new current document is shown on the active side (tab click, opened or closed document, side switch).
    onDocChanged: _syncPanes()
    onPanelOpenChanged: if (_restored) windowState.panelOpen = panelOpen
    onHistoryOpenChanged: if (_restored) windowState.historyOpen = historyOpen
    onDestinationChanged: {
        if (_restored)
            windowState.destination = destination
        _autoConnect()
    }

    onClosing: close => {
        if (!forceClose && AppController.hasUnsavedChanges()) {
            close.accepted = false
            quitDialog.openDialog()
            return
        }
        // Flush a pending geometry store while the window is still visible.
        if (storeTimer.running) {
            _commitGeometry()
            storeTimer.stop()
        }
    }

    // The window icon has a dark and a light variant, it follows the effective theme.
    readonly property bool darkTheme: Theme.dark
    onDarkThemeChanged: AppController.setWindowIconDark(darkTheme)

    Component.onCompleted: {
        AppController.setWindowIconDark(darkTheme)
        _restoreState()
    }

    readonly property int defaultWidth: 1280
    readonly property int defaultHeight: 800

    width: defaultWidth
    height: defaultHeight
    minimumWidth: 960
    minimumHeight: 600
    visible: true
    title: doc ? qsTr("%1 - Structura Systems").arg(doc.title) : qsTr("Structura Systems")

    Material.theme: Theme.materialTheme
    Material.primary: Theme.primary
    Material.accent: Theme.primary
    Material.background: Theme.surface
    Material.foreground: Theme.textOnSurface

    Settings {
        id: windowState

        category: "Window"
        property int x: 0
        property int y: 0
        property int width: 1280
        property int height: 800
        property bool hasPosition: false
        property bool maximized: false
        property bool panelOpen: true
        property bool historyOpen: false
        property int destination: 0
        property int problemsHeight: 190
        property int panelWidth: Theme.panelWidth
    }

    Binding {
        target: windowState
        property: "problemsHeight"
        value: problemsSheet.bodyHeight
        when: root._restored
        restoreMode: Binding.RestoreNone
    }

    Connections {
        target: Qt.application

        function onAboutToQuit() {
            windowState.sync()
        }
    }

    // ---------------------------------------------------------------- tooltips
    // Every attached ToolTip.text / ToolTip.visible shares one ToolTip instance per engine. Give it the plain-tooltip look once.
    Item {
        id: tooltipStyler

        Component.onCompleted: {
            const tip = tooltipStyler.ToolTip.toolTip
            tip.width = Qt.binding(() => Math.min(tip.implicitWidth, Theme.tooltipMaxWidth))
            tip.topPadding = Theme.spacingXs
            tip.bottomPadding = Theme.spacingXs
            tip.leftPadding = Theme.spacingS
            tip.rightPadding = Theme.spacingS
            tip.background = tooltipSurface.createObject(tooltipStyler)
            // Assigned from JavaScript the new content item is not reparented, so it is created inside the popup item.
            const label = tooltipLabel.createObject(tip.background.parent, { tip: tip })
            tip.contentItem = label
        }

        Component { id: tooltipSurface; TooltipSurface { } }
        Component { id: tooltipLabel; TooltipLabel { } }
    }

    // ---------------------------------------------------------------- shortcuts
    Shortcut { sequences: ["Ctrl+O"]; onActivated: root.openFolder() }
    Shortcut { sequences: ["Ctrl+Shift+O"]; onActivated: root.openFiles() }
    Shortcut { sequences: ["Ctrl+N"]; onActivated: root.newProject(false) }
    Shortcut { sequences: ["Ctrl+S"]; onActivated: root.saveCurrent() }
    Shortcut { sequences: ["F5"]; onActivated: root.parseCurrent() }
    Shortcut {
        sequences: [StandardKey.Find]
        enabled: root.doc !== null
        onActivated: root.openSearch()
    }
    // The side that is hidden when the split is closed does not keep an open find widget.
    onSplitOpenChanged: {
        if (!splitOpen)
            rightPane.closeSearch()
    }
    // Next and previous hit also work while the keyboard focus is in the editor (the field of the bar handles the keys itself).
    Shortcut {
        sequences: ["F3"]
        enabled: root.doc !== null && root.activeEditorPane().searchOpen
        onActivated: root.activeEditorPane().searchNext()
    }
    Shortcut {
        sequences: ["Shift+F3"]
        enabled: root.doc !== null && root.activeEditorPane().searchOpen
        onActivated: root.activeEditorPane().searchPrevious()
    }
    Shortcut {
        sequences: ["Ctrl+W"]
        enabled: root.doc !== null
        onActivated: root.requestClose(AppController.currentIndex, root.doc.title, root.doc.modified)
    }
    Shortcut { sequences: ["Ctrl+,"]; onActivated: settingsDialog.open() }
    Shortcut {
        sequences: ["Ctrl+\\"]
        enabled: root.splitOpen || AppController.documents.count > 1
        onActivated: root.toggleSplit()
    }
    Shortcut { sequences: [StandardKey.Quit]; onActivated: root.close() }

    // ---------------------------------------------------------------- reactions to the view models
    Connections {
        target: AppController

        function onNotify(level, message, details) {
            snackbar.show(level, message, details)
        }

        function onAutoConnectRetryRequested() {
            root._autoConnect()
        }

        // A connection that the user started found a certificate that is not valid: ask before anything is sent to the server.
        function onCertificateRequested(details) {
            certificateDialog.openFor(details)
        }

        // The remote changed while the certificate was shown: the dialog closes without an answer (there is nothing left to answer).
        function onCertificateRequestWithdrawn() {
            certificateDialog.withdraw()
        }
    }

    // The document of the other side may disappear or become the current one.
    Connections {
        target: AppController.documents

        function onCountChanged() {
            root.validateSplit()
        }
    }

    Connections {
        target: AppController

        function onCurrentDocumentChanged() {
            root.validateSplit()
        }
    }

    // A parser run with findings opens the problem list.
    Connections {
        target: root.doc

        function onProblemsChanged() {
            Qt.callLater(() => {
                if (AppController.problems.count > 0)
                    problemsSheet.expanded = true
            })
        }
    }

    // ---------------------------------------------------------------- layout
    RowLayout {
        anchors.fill: parent
        spacing: 0

        NavigationRail {
            Layout.fillHeight: true
            currentIndex: root.destination
            twinsVisible: AppController.digitalTwinsEnabled
            onDestinationClicked: index => root.selectDestination(index)
        }

        // Collapsible side panel. The content keeps its width while the container animates.
        Item {
            Layout.fillHeight: true
            Layout.preferredWidth: root.panelOpen ? root.effectivePanelWidth : 0
            clip: true
            Behavior on Layout.preferredWidth {
                enabled: !root.panelResizing
                NumberAnimation { duration: Theme.durationShort4; easing.type: Easing.BezierSpline; easing.bezierCurve: Theme.easingStandard }
            }

            StackLayout {
                width: root.effectivePanelWidth
                height: parent.height
                currentIndex: root.destination

                ExplorerPane {
                    onOpenFolderRequested: root.openFolder()
                    onOpenFilesRequested: root.openFiles()
                    onNewProjectRequested: root.newProject(false)
                }
                OnlinePane {
                    onNewProjectRequested: root.newProject(true)
                    onSettingsRequested: settingsDialog.open()
                    onAddUsageRequested: (projectId, name) => addUsageDialog.openFor(projectId, name)
                    onAddUsagePickerRequested: addUsageDialog.openPicker()
                    onManageUsagesRequested: settingsDialog.open()
                    onRemoveUsageRequested: (usageId, name) => root.confirmRemoveUsage(usageId, name)
                }
                DigitalTwinPane {
                    onCreateRequested: wizard.openWizard()
                    onSettingsRequested: settingsDialog.open()
                }
            }

            Rectangle {
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                width: 1
                color: panelHandle.containsMouse || root.panelResizing ? Theme.primary : Theme.outlineVariant
            }

            // Drag handle on the right edge to resize the panel; double click restores the default width.
            MouseArea {
                id: panelHandle

                property real startX: 0
                property real startWidth: 0

                anchors.right: parent.right
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                width: 6
                visible: root.panelOpen
                hoverEnabled: true
                cursorShape: Qt.SplitHCursor
                preventStealing: true

                onPressed: mouse => {
                    startX = mapToItem(null, mouse.x, 0).x
                    startWidth = root.effectivePanelWidth
                    root.panelResizing = true
                }
                onPositionChanged: mouse => {
                    if (!pressed)
                        return
                    root.panelWidth = root.clampPanelWidth(startWidth + mapToItem(null, mouse.x, 0).x - startX)
                }
                onReleased: {
                    root.panelResizing = false
                    windowState.panelWidth = Math.round(root.panelWidth)
                }
                onCanceled: root.panelResizing = false
                onDoubleClicked: {
                    root.panelWidth = Theme.panelWidth
                    windowState.panelWidth = Theme.panelWidth
                }
            }
        }

        // ------------------------------------------------------------ main area
        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            // Top bar: tabs and document actions
            Pane {
                Layout.fillWidth: true
                padding: 0
                implicitHeight: 48
                Material.background: Theme.surface

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: Theme.spacingS
                    anchors.rightMargin: Theme.spacingS
                    spacing: 0

                    IconToolButton {
                        iconSource: root.panelOpen ? Theme.iconPanelClose : Theme.iconPanelOpen
                        tip: root.panelOpen ? qsTr("Hide side panel") : qsTr("Show side panel")
                        onClicked: root.panelOpen = !root.panelOpen
                    }

                    TabBar {
                        id: tabs

                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        currentIndex: AppController.currentIndex
                        // Hidden (overflowed) tabs have width 0; a gap per tab would remain with the default spacing of 1.
                        spacing: 0
                        Material.background: "transparent"
                        background: null
                        // Own list without the stock 2 px highlight; every tab draws its own 3 px indicator.
                        contentItem: ListView {
                            model: tabs.contentModel
                            currentIndex: tabs.currentIndex
                            spacing: tabs.spacing
                            orientation: ListView.Horizontal
                            boundsBehavior: Flickable.StopAtBounds
                            flickableDirection: Flickable.AutoFlickIfNeeded
                            snapMode: ListView.SnapToItem
                            // Left/Right follow the model order, which includes hidden tabs: handled by tabs.selectNeighbour().
                            keyNavigationEnabled: false
                            Keys.onLeftPressed: event => { tabs.selectNeighbour(-1); event.accepted = true }
                            Keys.onRightPressed: event => { tabs.selectNeighbour(1); event.accepted = true }
                            highlightMoveDuration: Theme.durationMedium1
                            highlightResizeDuration: 0
                            highlightRangeMode: ListView.ApplyRange
                            preferredHighlightBegin: 48
                            preferredHighlightEnd: width - 48
                            highlight: null
                        }

                        // Number of tabs that do not fit and are reachable through the overflow button.
                        property int overflowCount: 0
                        // Model rows of the hidden tabs (reassigned when it changes, so bindings on it are re-evaluated).
                        property var overflowedRows: []

                        // Selects the previous/next tab that is not hidden and gives it the keyboard focus.
                        function selectNeighbour(step) {
                            for (let i = tabs.currentIndex + step; i >= 0 && i < tabRepeater.count; i += step) {
                                const item = tabRepeater.itemAt(i)
                                if (!item || item.overflowed)
                                    continue
                                tabs.setCurrentIndex(i)
                                item.forceActiveFocus()
                                return
                            }
                        }

                        function scheduleOverflow() {
                            Qt.callLater(tabs.updateOverflow)
                        }

                        // Only the most recently used tabs stay visible when not all of them fit. The model order and the
                        // indices do not change, hidden tabs are merely collapsed to width 0.
                        function updateOverflow() {
                            const items = []
                            let sum = 0
                            for (let i = 0; i < tabRepeater.count; i++) {
                                const item = tabRepeater.itemAt(i)
                                if (!item)
                                    continue
                                items.push(item)
                            }
                            // The array is untyped, so the properties of the tab delegate are found.
                            for (const item of items)
                                sum += item.naturalWidth

                            // The width is measured including the overflow button: whether the button is shown must not change the
                            // result, otherwise showing it (which narrows the bar) could flip the decision back and forth.
                            const buttonWidth = overflowButton.width
                            const total = tabs.availableWidth + (tabs.overflowCount > 0 ? buttonWidth : 0)
                            const hidden = []
                            if (sum > total) {
                                const available = total - buttonWidth
                                // The current tab and the tab of the other split side always stay visible.
                                const candidates = []
                                let used = 0
                                for (const item of items) {
                                    if (item.index === AppController.currentIndex || item.onOtherSide || item.activeFocus)
                                        used += item.naturalWidth
                                    else
                                        candidates.push(item)
                                }
                                // Strictly most recently used first: the first tab that does not fit ends the walk.
                                candidates.sort((a, b) => b.lastUsed - a.lastUsed)
                                let fits = true
                                for (const item of candidates) {
                                    if (fits && used + item.naturalWidth <= available) {
                                        used += item.naturalWidth
                                    } else {
                                        fits = false
                                        hidden.push(item)
                                    }
                                }
                            }

                            const rows = []
                            for (const item of items) {
                                const isHidden = hidden.indexOf(item) >= 0
                                item.overflowed = isHidden
                                if (isHidden)
                                    rows.push(item.index)
                            }
                            // Only reassigned on a real change: the menu is rebuilt from it.
                            if (rows.length !== tabs.overflowedRows.length || rows.some((row, i) => row !== tabs.overflowedRows[i]))
                                tabs.overflowedRows = rows
                            tabs.overflowCount = rows.length
                        }

                        onAvailableWidthChanged: scheduleOverflow()
                        Component.onCompleted: scheduleOverflow()
                        Connections {
                            target: root
                            function onOtherDocChanged() { tabs.scheduleOverflow() }
                        }
                        Connections {
                            target: AppController
                            function onCurrentIndexChanged() { tabs.scheduleOverflow() }
                        }

                        onCurrentIndexChanged: {
                            if (currentIndex === AppController.currentIndex)
                                return
                            // The tab of the inactive side switches the side instead of showing the document twice.
                            if (root.splitOpen && currentIndex >= 0
                                    && currentIndex === AppController.documents.indexOfDocument(root.otherDoc))
                                root.activatePane(1 - root.activePane)
                            else
                                AppController.currentIndex = currentIndex
                        }

                        Repeater {
                            id: tabRepeater

                            model: AppController.documents
                            // Synchronous, so a new tab does not show up in a bar that is too wide for a frame. The tab is
                            // fully created here (its implicitWidth is valid); the deferred update corrects partial states
                            // while the repeater is still creating its first items.
                            onItemAdded: {
                                tabs.updateOverflow()
                                tabs.scheduleOverflow()
                            }
                            onItemRemoved: tabs.scheduleOverflow()

                            TabButton {
                                id: tab

                                required property int index
                                required property string title
                                required property bool modified
                                required property DocumentModel document
                                required property double lastUsed

                                // Width of the tab when it is shown (depends on implicitWidth only, not on width or visible).
                                readonly property real naturalWidth: Math.min(Math.max(implicitWidth, 120), 240)
                                // Set by TabBar.updateOverflow(): the tab does not fit and is reachable through the overflow menu.
                                property bool overflowed: false

                                width: overflowed ? 0 : naturalWidth
                                visible: !overflowed
                                onLastUsedChanged: tabs.scheduleOverflow()
                                onNaturalWidthChanged: tabs.scheduleOverflow()
                                onActiveFocusChanged: tabs.scheduleOverflow()
                                padding: 0
                                topPadding: 0
                                bottomPadding: 0
                                leftPadding: Theme.spacingM
                                rightPadding: Theme.spacingXs

                                // The tab shown on the inactive side of the split editor.
                                readonly property bool onOtherSide: root.splitOpen && tab.document === root.otherDoc

                                // The menu gets the index of its tab; the current document is not changed.
                                function openMenu() {
                                    tabMenu.tabIndex = tab.index
                                    tabMenu.tabOnline = tab.document !== null && tab.document.isOnline
                                    tabMenu.popup()
                                }

                                background: Item {
                                    StateLayer {
                                        color: tab.checked ? Theme.primary : Theme.textOnSurfaceVariant
                                        hovered: tab.hovered
                                        pressed: tab.down
                                        focused: tab.visualFocus
                                    }
                                    // Marks the tab that is shown on the inactive side of the split editor.
                                    Rectangle {
                                        anchors.bottom: parent.bottom
                                        anchors.left: parent.left
                                        anchors.right: parent.right
                                        height: 2
                                        visible: tab.onOtherSide
                                        color: Theme.outlineVariant
                                    }
                                    // Active indicator of Material Design 3 primary tabs: as wide as the title (at least 24 px) and
                                    // centred under it. The modified marker and the close button are not part of the width.
                                    Rectangle {
                                        anchors.bottom: parent.bottom
                                        x: tab.leftPadding + tabTitle.x + (tabTitle.contentWidth - width) / 2
                                        width: Math.max(Theme.spacingXl, tabTitle.contentWidth)
                                        height: 3
                                        topLeftRadius: 3
                                        topRightRadius: 3
                                        visible: tab.checked
                                        color: Theme.primary
                                    }
                                    FocusRing { active: tab.visualFocus; inset: true }
                                }

                                TapHandler {
                                    acceptedButtons: Qt.RightButton
                                    onTapped: tab.openMenu()
                                }
                                // Dragging a tab onto a side of the editor shows it there (see the DropArea of the editor).
                                DragHandler {
                                    target: null
                                    acceptedButtons: Qt.LeftButton
                                    dragThreshold: 10
                                    grabPermissions: PointerHandler.CanTakeOverFromAnything
                                    enabled: !root.busy
                                    onActiveChanged: {
                                        if (active)
                                            root.beginTabDrag(tab.document, tab.title, centroid.scenePosition)
                                        else
                                            root.endTabDrag()
                                    }
                                    onCentroidChanged: {
                                        if (active)
                                            root.moveTabDrag(centroid.scenePosition)
                                    }
                                }
                                Keys.onReturnPressed: event => { tab.click(); event.accepted = true }
                                Keys.onEnterPressed: event => { tab.click(); event.accepted = true }
                                // The Menu key and Shift+F10 open the menu of the focused tab.
                                Keys.onPressed: event => {
                                    if (event.key === Qt.Key_Menu || (event.key === Qt.Key_F10 && (event.modifiers & Qt.ShiftModifier))) {
                                        tab.openMenu()
                                        event.accepted = true
                                    }
                                }

                                contentItem: RowLayout {
                                    spacing: Theme.spacingS
                                    Label {
                                        id: tabTitle

                                        Layout.fillWidth: true
                                        text: tab.title
                                        elide: Text.ElideRight
                                        font: Theme.typeTitleSmall
                                        color: tab.checked ? Theme.primary : Theme.textOnSurfaceVariant
                                    }
                                    Label {
                                        visible: tab.modified
                                        text: "●"
                                        font: Theme.typeLabelSmall
                                        color: Theme.primary
                                        ToolTip.visible: modifiedHover.hovered
                                        ToolTip.text: qsTr("Unsaved changes")
                                        ToolTip.delay: Theme.tooltipDelay
                                        HoverHandler { id: modifiedHover }
                                    }
                                    IconToolButton {
                                        iconSource: Theme.iconClose
                                        iconSize: Theme.iconSizeSmall
                                        containerSize: 28
                                        enabled: !root.busy
                                        tip: qsTr("Close (Ctrl+W)")
                                        onClicked: root.requestClose(tab.index, tab.title, tab.modified)
                                    }
                                }
                            }
                        }
                    }

                    IconToolButton {
                        id: overflowButton
                        visible: tabs.overflowCount > 0
                        iconSource: Theme.iconExpand
                        tip: qsTr("More open documents (%1)").arg(tabs.overflowCount)
                        onClicked: overflowMenu.popup(overflowButton, overflowButton.width - overflowMenu.implicitWidth, overflowButton.height)

                        AppMenu {
                            id: overflowMenu

                            // The rows may shift when a document is closed: never keep the menu open across that.
                            Connections {
                                target: AppController.documents
                                function onCountChanged() { overflowMenu.close() }
                            }

                            // One entry per hidden tab. Hidden documents have no entry at all, so the keyboard cannot reach them.
                            Instantiator {
                                model: tabs.overflowedRows
                                delegate: MenuItem {
                                    id: overflowItem

                                    required property int modelData
                                    // Resolved once; the entry acts on the document, not on a row that may have shifted.
                                    readonly property DocumentModel entryDocument: AppController.documents.at(overflowItem.modelData)

                                    text: overflowItem.entryDocument === null ? ""
                                          : overflowItem.entryDocument.modified ? overflowItem.entryDocument.title + " ●"
                                                                                : overflowItem.entryDocument.title
                                    onTriggered: {
                                        const row = AppController.documents.indexOfDocument(overflowItem.entryDocument)
                                        if (row >= 0)
                                            root.showTab(row)
                                    }
                                }
                                onObjectAdded: (index, object) => overflowMenu.insertItem(index, object)
                                onObjectRemoved: (index, object) => overflowMenu.removeItem(object)
                            }
                        }
                    }
                    IconToolButton {
                        iconSource: Theme.iconSplit
                        toggle: true
                        checked: root.splitOpen
                        enabled: root.splitOpen || AppController.documents.count > 1
                        tip: root.splitOpen ? qsTr("Close split view") : qsTr("Split editor (Ctrl+\\)")
                        onClicked: root.toggleSplit()
                    }
                    BranchChip {
                        visible: root.isOnlineDoc
                        enabled: !root.busy && AppController.currentDocumentReachable
                        branchName: root.doc ? root.doc.branchName : ""
                        detached: root.doc !== null && root.doc.detached
                        onBranchSelected: (branchId, name) => root.requestSwitchBranch(branchId, name)
                        onNewBranchRequested: newBranchDialog.openFor("")
                    }
                    IconToolButton {
                        visible: root.isOnlineDoc
                        iconSource: Theme.iconHistory
                        toggle: true
                        checked: root.historyOpen
                        tip: root.historyOpen ? qsTr("Hide history") : qsTr("Show history")
                        onClicked: root.historyOpen = !root.historyOpen
                    }
                    Rectangle {
                        visible: root.isOnlineDoc
                        Layout.preferredWidth: 1
                        Layout.preferredHeight: 24
                        Layout.leftMargin: Theme.spacingXs
                        Layout.rightMargin: Theme.spacingXs
                        color: Theme.outlineVariant
                    }
                    IconToolButton {
                        iconSource: Theme.iconSearch
                        tip: qsTr("Search in document (Ctrl+F)")
                        enabled: root.doc !== null
                        onClicked: root.openSearch()
                    }
                    IconToolButton {
                        iconSource: Theme.iconSave
                        tip: qsTr("Save (Ctrl+S)")
                        enabled: root.canSave
                        onClicked: root.saveCurrent()
                    }
                    IconToolButton {
                        iconSource: Theme.iconParse
                        tip: qsTr("Parse and check (F5)")
                        enabled: root.canParse
                        onClicked: root.parseCurrent()
                    }
                    IconToolButton {
                        iconSource: Theme.iconCommit
                        tip: root.doc !== null && root.doc.detached ? qsTr("Return to the branch head to commit")
                                                                     : qsTr("Commit to server")
                        enabled: root.canCommit
                        onClicked: commitDialog.open()
                    }
                    IconToolButton {
                        iconSource: Theme.iconUpload
                        tip: qsTr("Upload as new online project")
                        enabled: root.canUpload
                        onClicked: AppController.uploadCurrent()
                    }
                    Rectangle {
                        Layout.preferredWidth: 1
                        Layout.preferredHeight: 24
                        Layout.leftMargin: Theme.spacingXs
                        Layout.rightMargin: Theme.spacingXs
                        color: Theme.outlineVariant
                    }
                    IconToolButton {
                        iconSource: Theme.dark ? Theme.iconLightMode : Theme.iconDarkMode
                        tip: Theme.dark ? qsTr("Switch to light theme") : qsTr("Switch to dark theme")
                        onClicked: root.toggleTheme()
                    }
                    IconToolButton {
                        iconSource: Theme.iconSettings
                        tip: qsTr("Settings (Ctrl+,)")
                        onClicked: settingsDialog.open()
                    }
                    IconToolButton {
                        id: moreButton
                        iconSource: Theme.iconMore
                        tip: qsTr("More")
                        onClicked: moreMenu.popup(moreButton, moreButton.width - moreMenu.implicitWidth, moreButton.height)

                        AppMenu {
                            id: moreMenu

                            MenuItem {
                                text: qsTr("Quickstart")
                                icon.source: Theme.iconQuickstart
                                onTriggered: AppController.openQuickstart()
                            }
                            MenuItem {
                                text: qsTr("About")
                                icon.source: Theme.iconInfo
                                onTriggered: aboutDialog.open()
                            }
                        }
                    }
                }

                Rectangle {
                    anchors.bottom: parent.bottom
                    anchors.left: parent.left
                    anchors.right: parent.right
                    height: 1
                    color: Theme.outlineVariant
                }
            }

            // Editor or empty state, history panel on the right
            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 0

                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 0

                    Item {
                        Layout.fillWidth: true
                        Layout.fillHeight: true

                        SplitView {
                            id: splitView

                            anchors.fill: parent
                            orientation: Qt.Horizontal
                            visible: root.doc !== null

                            handle: Rectangle {
                                implicitWidth: 1
                                color: SplitHandle.pressed || SplitHandle.hovered ? Theme.primary : Theme.outlineVariant
                            }

                            EditorPane {
                                id: leftPane

                                SplitView.fillWidth: true
                                SplitView.minimumWidth: 320
                                document: root.leftDoc
                                active: root.activePane === 0
                                split: root.splitOpen
                                onActivationRequested: root.activatePane(0)
                                onReturnRequested: AppController.returnToBranchHead()
                                onNewBranchRequested: newBranchDialog.openFor(document ? document.commitId : "")
                            }

                            EditorPane {
                                id: rightPane

                                SplitView.preferredWidth: splitView.width / 2
                                SplitView.minimumWidth: 320
                                visible: root.splitOpen
                                document: root.rightDoc
                                active: root.activePane === 1
                                split: root.splitOpen
                                onActivationRequested: root.activatePane(1)
                                onReturnRequested: AppController.returnToBranchHead()
                                onNewBranchRequested: newBranchDialog.openFor(document ? document.commitId : "")
                            }
                        }

                        // Drop target for dragged tabs: the side under the pointer is highlighted and gets the document.
                        DropArea {
                            id: tabDropArea

                            /** 0 left, 1 right */
                            property int side: 0
                            readonly property real splitX: root.splitOpen ? leftPane.width : width / 2

                            anchors.fill: parent
                            enabled: root.doc !== null
                            keys: ["structura/tab"]
                            onEntered: drag => side = drag.x < splitX ? 0 : 1
                            onPositionChanged: drag => side = drag.x < splitX ? 0 : 1
                            onDropped: drop => {
                                const side = drop.x < splitX ? 0 : 1
                                drop.accept()
                                // Changing the documents while the drop is delivered could delete the drag source.
                                const document = root.draggedDoc
                                Qt.callLater(() => root.placeDocument(document, side))
                            }

                            Rectangle {
                                visible: tabDropArea.containsDrag
                                x: tabDropArea.side === 0 ? 0 : tabDropArea.splitX
                                y: 0
                                width: tabDropArea.side === 0 ? tabDropArea.splitX : tabDropArea.width - tabDropArea.splitX
                                height: tabDropArea.height
                                color: Theme.primaryContainer
                                opacity: 0.7
                                border.width: 2
                                border.color: Theme.primary
                            }
                        }

                        StartPage {
                            anchors.fill: parent
                            visible: root.doc === null
                            onOpenFolderRequested: root.openFolder()
                            onOpenFilesRequested: root.openFiles()
                            onNewProjectRequested: root.newProject(false)
                        }
                    }
                }

                // Collapsible history panel. The content keeps its width while the container animates.
                Item {
                    Layout.fillHeight: true
                    Layout.preferredWidth: root.historyVisible ? Theme.historyWidth : 0
                    clip: true
                    Behavior on Layout.preferredWidth {
                        NumberAnimation { duration: Theme.durationShort4; easing.type: Easing.BezierSpline; easing.bezierCurve: Theme.easingStandard }
                    }

                    HistoryPanel {
                        width: Theme.historyWidth
                        height: parent.height
                        branchName: root.doc ? root.doc.branchName : ""
                        onCheckoutRequested: commitId => root.requestCheckout(commitId)
                        onNewBranchRequested: commitId => newBranchDialog.openFor(commitId)
                        onCloseRequested: root.historyOpen = false
                    }

                    Rectangle {
                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.bottom: parent.bottom
                        width: 1
                        color: Theme.outlineVariant
                    }
                }
            }

            ProblemsSheet {
                id: problemsSheet
                Layout.fillWidth: true
                visible: root.doc !== null
                onProblemActivated: row => (root.activePane === 0 ? leftPane : rightPane).scrollToRow(row)
            }
        }
    }

    footer: StatusBar {
        elementCount: root.doc ? root.doc.count : -1
    }

    // Follows the pointer while a tab is dragged; it carries the drag to the DropArea of the editor.
    Rectangle {
        id: tabDragGhost

        parent: Overlay.overlay
        z: 1000
        visible: root.draggedDoc !== null
        width: Math.min(Math.max(ghostLabel.implicitWidth + 24, 120), 240)
        height: 32
        radius: Theme.shapeExtraSmall
        color: Theme.surfaceContainerLow
        border.width: 1
        border.color: Theme.primary
        opacity: 0.9

        Drag.active: root.draggedDoc !== null
        Drag.keys: ["structura/tab"]
        Drag.hotSpot.x: width / 2
        Drag.hotSpot.y: height / 2

        Label {
            id: ghostLabel
            anchors.fill: parent
            anchors.leftMargin: Theme.spacingM
            anchors.rightMargin: Theme.spacingM
            verticalAlignment: Text.AlignVCenter
            text: root.draggedTitle
            elide: Text.ElideRight
            color: Theme.textOnSurface
        }
    }

    Snackbar {
        id: snackbar
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: Theme.spacingL
        z: 100
        onDetailsRequested: details => {
            detailsDialog.details = details
            detailsDialog.open()
        }
    }

    // ---------------------------------------------------------------- dialogs
    FolderDialog {
        id: folderDialog
        title: qsTr("Open folder")
        currentFolder: AppController.settings.workingDirectoryUrl
        onAccepted: AppController.openFolder(selectedFolder)
    }

    FileDialog {
        id: fileDialog
        title: qsTr("Open files")
        fileMode: FileDialog.OpenFiles
        currentFolder: AppController.settings.workingDirectoryUrl
        nameFilters: [qsTr("Project files (*.md *.kerml *.sysml *.xml *.json)"), qsTr("All files (*)")]
        onAccepted: AppController.openFiles(selectedFiles)
    }

    SettingsDialog {
        id: settingsDialog
        onAddUsageRequested: addUsageDialog.openPicker()
        onRemoveUsageRequested: (usageId, name) => root.confirmRemoveUsage(usageId, name)
        onAddRemoteRequested: remoteDialog.openForNew()
        onEditRemoteRequested: remoteId => root.editRemote(remoteId)
        onRemoveRemoteRequested: (remoteId, name) => removeRemoteDialog.openForRemote(remoteId, name)
    }
    // Adds / edits a remote, and asks before one is removed (the settings and the Online panel open them).
    RemoteDialog { id: remoteDialog }
    ConfirmDeleteDialog {
        id: removeRemoteDialog
        onConfirmed: (row, remoteId) => AppController.removeRemote(remoteId)
    }
    // The one dialog for adding a project usage, and the one that asks before one is removed (used by the project list, the tab
    // menu and the settings).
    AddUsageDialog { id: addUsageDialog }
    ConfirmDeleteDialog {
        id: removeUsageDialog
        // The document the confirmation was asked for; the usage belongs to it, not to whatever tab is shown now.
        property var usageDocument: null
        onConfirmed: (row, usageId) => {
            if (usageDocument !== root.doc) {
                AppController.notify(2, qsTr("The project usage was not removed."),
                                     qsTr("The current document changed while the confirmation was open."))
                return
            }
            AppController.removeRemoteUsage(usageId)
        }
    }

    // Context menu of a tab: split view and, for online documents, their project usages.
    AppMenu {
        id: tabMenu

        /** Index of the tab the menu was opened for. */
        property int tabIndex: -1
        property bool tabOnline: false
        readonly property bool usable: AppController.connected

        MenuItem {
            enabled: tabMenu.tabIndex >= 0 && AppController.documents.at(tabMenu.tabIndex) !== root.doc
            text: root.splitOpen ? qsTr("Open on the other side") : qsTr("Open to the side")
            onTriggered: root.openToSide(tabMenu.tabIndex)
        }
        MenuItem {
            enabled: root.splitOpen
            text: qsTr("Close split view")
            onTriggered: root.closeSplit()
        }
        MenuSeparator { visible: tabMenu.tabOnline }
        MenuItem {
            visible: tabMenu.tabOnline
            height: visible ? implicitHeight : 0
            enabled: tabMenu.usable && !root.busy
            text: qsTr("Add project usage…")
            onTriggered: {
                // The usages belong to the current document.
                root.showTab(tabMenu.tabIndex)
                addUsageDialog.openPicker()
            }
        }
        MenuItem {
            visible: tabMenu.tabOnline
            height: visible ? implicitHeight : 0
            text: qsTr("Manage project usages…")
            onTriggered: {
                root.showTab(tabMenu.tabIndex)
                settingsDialog.open()
            }
        }
    }
    NewProjectDialog { id: newProjectDialog }
    CommitDialog { id: commitDialog }
    NewBranchDialog { id: newBranchDialog }
    CloseDocumentDialog { id: closeDialog }
    DiscardChangesDialog { id: discardDialog }
    // The certificate of the server of a connection is not valid; the answer goes to the AppController, which holds what was asked.
    CertificateDialog {
        id: certificateDialog
        onTrusted: fingerprint => AppController.acceptCertificate(fingerprint)
        onDeclined: fingerprint => AppController.rejectCertificate(fingerprint)
    }
    QuitDialog {
        id: quitDialog
        onQuitAccepted: {
            root.forceClose = true
            root.close()
        }
    }
    AboutDialog { id: aboutDialog }
    DetailsDialog { id: detailsDialog }
    DigitalTwinWizard { id: wizard }
}
