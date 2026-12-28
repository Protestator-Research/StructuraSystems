pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import StructuraSystems
import StructuraSystems.Mermaid

// Card for one textual element (row) of a document: preview by default, inline editor on demand.
Pane {
    id: card

    required property int row
    required property string language
    required property string body
    required property string headerTitle
    required property string headerAuthor
    required property int problemCount
    required property ElementTreeModel elementTree
    required property int elementCount
    /** Packages this card continues, as list of {name, row}: row of the card that declares the package first. */
    property var continuedPackages: []
    /** Errors and warnings of the body as list of {start, length, line, severity, message}, positions in normalizedBody. */
    property var problemMarks: []
    /** What a Mermaid card contains as {kind, errors, diagram, title, description} (see MermaidInfo), else empty. */
    property var mermaidInfo: ({})
    readonly property bool isMermaid: language === "Mermaid"
    /** The document of the card; its last parse supplies the names of the libraries for the code completion. */
    property DocumentModel document
    /** The hits of the find widget of the editor side. Null without a search. */
    property DocumentSearchModel search
    property bool first: false
    property bool last: false
    /** True while no editing is allowed (background work in progress). */
    property bool locked: false
    /** Briefly true after the user navigated here from the problem list. */
    property bool flash: false
    property bool editing: false
    /** True while the model elements of this section are shown. */
    property bool modelExpanded: false
    /** Headings of the whole document as list of {level, title, row}, shown by a [toc] element. */
    property var tableOfContents: []
    /** True for a Markdown element that only contains the [toc] marker. */
    readonly property bool isToc: language === "Markdown" && body.trim().toLowerCase() === "[toc]"
    /** The text hits in the body of this card as list of {start, length}; empty while there is no search. */
    readonly property var searchRanges: {
        if (!search || search.query === "" || search.revision < 0)
            return []
        return search.hitsForRow(row)
    }
    /** Start of the current text hit if it is in this card, else -1. */
    readonly property int currentSearchStart: search && search.currentRow === row && search.currentKind === DocumentSearchModel.Text ? search.currentStart : -1
    /** Index of the node of the current element hit if it is in this card, else -1. */
    readonly property int currentSearchNode: search && search.currentRow === row && search.currentKind === DocumentSearchModel.Element ? search.currentNodeIndex : -1
    /**
     * The body as the text document of the card holds it (every line break is one LF), which the positions of the text hits
     * refer to. The stored body is not changed.
     */
    readonly property string normalizedBody: body.replace(/\r\n?/g, "\n")
    /** The text item that shows the body (code view or editor); the position of a text hit is looked up in it. */
    property Item searchTextItem: null
    /** Height of a row of the tree of model elements. */
    readonly property int treeRowHeight: 56

    signal commitRequested(string text, string language)
    signal moveRequested(int target)
    signal insertRequested(int targetRow, string language)
    signal deleteRequested
    signal tocEntryActivated(int row)
    /** The tree row of the current element hit is selected (the search then makes sure it is visible). */
    signal searchHitShown

    /** Colours of the line numbers for the marked lines of a highlighter (see SysMLHighlighter.problemLines). */
    function problemLineColors(lines) {
        const colors = {}
        for (const line in lines)
            colors[line] = Theme.severityColor(lines[line])
        return colors
    }

    function startEdit() {
        if (!locked)
            editing = true;
    }

    function copyText(text) {
        clipboard.text = text;
        clipboard.selectAll();
        clipboard.copy();
        clipboard.text = "";
    }

    function _closeEditor() {
        editing = false;
    }

    /**
     * The user navigated to the current hit of the search in this card (not while the hits are updated after a change): a
     * model element is revealed by opening the model elements and selecting its node. Only here the tree is opened, so a tree
     * the user closed stays closed.
     */
    function showSearchHit() {
        if (currentSearchNode < 0 || !elementTree)
            return;
        modelExpanded = true;
        // The tree has to be laid out first.
        Qt.callLater(() => {
            card._selectSearchNode();
            card.searchHitShown();
        });
    }

    /** Selects the node of the current element hit in the tree, if the tree is open. */
    function _selectSearchNode() {
        const node = currentSearchNode;
        if (node < 0 || !elementTree || !modelExpanded)
            return;
        const index = elementTree.indexOfNode(node);
        if (!index.valid)
            return;
        tree.expandToIndex(index);
        tree.selectionModel.setCurrentIndex(index, ItemSelectionModel.ClearAndSelect);
        // The search field keeps the keyboard focus, so no focus ring is shown.
        tree.keyboardFocus = false;
        const treeRow = tree.rowAtIndex(index);
        if (treeRow >= 0)
            tree.positionViewAtRow(treeRow, TableView.Contain);
    }

    /**
     * The rectangle of the current hit in the coordinates of @p target, or null if there is none to show (no hit in this card,
     * rendered Markdown, a text that was changed in the editor, a closed tree). A text hit is looked up in the text item, an
     * element hit is the row of its node in the tree.
     */
    function searchHitRect(target) {
        if (currentSearchStart >= 0 && searchTextItem && searchTextItem.text === normalizedBody) {
            const r = searchTextItem.positionToRectangle(currentSearchStart);
            const p = searchTextItem.mapToItem(target, r.x, r.y);
            return Qt.rect(p.x, p.y, r.width, r.height);
        }
        if (currentSearchNode >= 0 && modelExpanded && elementTree) {
            const treeRow = tree.rowAtIndex(elementTree.indexOfNode(currentSearchNode));
            if (treeRow < 0)
                return null;
            const p = tree.mapToItem(target, 0, 0);
            return Qt.rect(p.x, p.y + treeRow * treeRowHeight - tree.contentY, tree.width, treeRowHeight);
        }
        return null;
    }

    // The search moved the current element hit (after a change of the document): the selection follows it, but the tree is not opened.
    onCurrentSearchNodeChanged: {
        if (currentSearchNode >= 0 && modelExpanded)
            Qt.callLater(_selectSearchNode);
    }

    onElementCountChanged: {
        if (elementCount === 0)
            modelExpanded = false;
    }

    onEditingChanged: {
        heightTimer.restart();
    }

    padding: 0
    // Outlined card: surface fill and a 1 px outline (drawn below), no shadow.
    Material.elevation: 0
    Material.roundedScale: Theme.shapeMedium
    Material.background: Theme.surface

    HoverHandler {
        id: hover
    }

    // Hidden helper that puts text onto the clipboard.
    TextEdit {
        id: clipboard
        visible: false
    }

    // True while the keyboard focus is on the card or on any control inside it, so that the hover-only toolbar is shown to keyboard users.
    readonly property bool focusInside: {
        let item = card.Window.activeFocusItem
        while (item) {
            if (item === card)
                return true
            item = item.parent
        }
        return false
    }
    readonly property bool actionsVisible: (!locked || editing) && (hover.hovered || editing || focusInside || actionMenu.visible)

    // The height change is animated only while switching between preview and editor, not while typing.
    Timer {
        id: heightTimer
        interval: 320
    }

    contentItem: Item {
        implicitWidth: content.implicitWidth
        implicitHeight: content.implicitHeight

        // Outline of the card. Doubles as highlight after a jump from the problem list.
        Rectangle {
            z: 1
            anchors.fill: parent
            radius: card.Material.roundedScale
            color: "transparent"
            border.width: card.flash || card.editing ? 2 : 1
            border.color: card.flash || card.editing ? Theme.primary : Theme.outlineVariant
            Behavior on border.color {
                ColorAnimation {
                    duration: Theme.durationMedium1
                    easing.type: Easing.BezierSpline
                    easing.bezierCurve: Theme.easingStandard
                }
            }
        }

        ColumnLayout {
            id: content
            anchors.fill: parent
            spacing: 0

            // ---------------------------------------------------------------- header
            RowLayout {
                Layout.fillWidth: true
                Layout.leftMargin: Theme.spacingL
                Layout.rightMargin: Theme.spacingS
                Layout.topMargin: Theme.spacingS
                Layout.preferredHeight: 48
                spacing: Theme.spacingS

                LanguageChip {
                    language: card.language
                }

                // The tooltip hovers the wrapper: a static chip does not receive pointer events itself.
                Item {
                    visible: card.problemCount > 0
                    implicitWidth: problemChip.implicitWidth
                    implicitHeight: problemChip.implicitHeight

                    Chip {
                        id: problemChip

                        text: card.problemCount === 1 ? qsTr("1 problem") : qsTr("%1 problems").arg(card.problemCount)
                        leadingIcon: Theme.iconError
                        containerColor: Theme.errorContainer
                        contentColor: Theme.textOnErrorContainer
                    }
                    HoverHandler {
                        id: badgeHover
                    }
                    ToolTip.visible: badgeHover.hovered
                    ToolTip.text: qsTr("This element has problems. Open the problem list for details.")
                    ToolTip.delay: Theme.tooltipDelay
                }

                // Chip that shows or hides the model elements parsed from this section.
                Chip {
                    id: elementChip

                    visible: card.elementCount > 0
                    interactive: true
                    text: card.elementCount === 1 ? qsTr("1 element") : qsTr("%1 elements").arg(card.elementCount)
                    trailingIcon: card.modelExpanded ? Theme.iconCollapse : Theme.iconExpand
                    containerColor: Theme.primaryContainer
                    contentColor: Theme.textOnPrimaryContainer
                    Accessible.name: card.modelExpanded ? qsTr("Hide the model elements of this section") : qsTr("Show the model elements of this section")
                    onClicked: card.modelExpanded = !card.modelExpanded
                    ToolTip.visible: hovered
                    ToolTip.text: Accessible.name
                    ToolTip.delay: Theme.tooltipDelay
                }

                ContinuedPackagesChip {
                    packages: card.continuedPackages
                    onPackageActivated: row => card.packageActivated(row)
                }

                Item {
                    Layout.fillWidth: true
                }

                RowLayout {
                    spacing: 0
                    opacity: card.actionsVisible ? 1 : 0
                    Behavior on opacity {
                        NumberAnimation {
                            duration: Theme.durationShort3
                            easing.type: Easing.BezierSpline
                            easing.bezierCurve: Theme.easingStandard
                        }
                    }

                    IconToolButton {
                        iconSource: card.editing ? Theme.iconPreview : Theme.iconEdit
                        tip: card.editing ? qsTr("Preview") : qsTr("Edit")
                        enabled: !card.locked
                        onClicked: card.editing ? card._closeEditor() : card.startEdit()
                    }
                    IconToolButton {
                        iconSource: Theme.iconMoveUp
                        tip: qsTr("Move up")
                        enabled: !card.locked && !card.first
                        onClicked: card.moveRequested(card.row - 1)
                    }
                    IconToolButton {
                        iconSource: Theme.iconMoveDown
                        tip: qsTr("Move down")
                        enabled: !card.locked && !card.last
                        onClicked: card.moveRequested(card.row + 1)
                    }
                    IconToolButton {
                        id: insertButton
                        iconSource: Theme.iconAdd
                        tip: qsTr("Insert element")
                        enabled: !card.locked
                        onClicked: actionMenu.popup(insertButton, 0, insertButton.height)
                    }
                    IconToolButton {
                        iconSource: Theme.iconTrash
                        tip: qsTr("Delete element")
                        enabled: !card.locked
                        onClicked: card.deleteRequested()
                    }
                }
            }

            // ---------------------------------------------------------------- body
            Item {
                id: bodyClip

                Layout.fillWidth: true
                implicitHeight: bodyLoader.item ? (bodyLoader.item as Item).implicitHeight + 16 : 16
                clip: true

                Behavior on implicitHeight {
                    enabled: heightTimer.running
                    NumberAnimation {
                        duration: Theme.durationShort4
                        easing.type: Easing.BezierSpline
                        easing.bezierCurve: Theme.easingStandard
                    }
                }

                Loader {
                    id: bodyLoader
                    x: Theme.spacingL
                    y: 0
                    width: parent.width - 2 * Theme.spacingL
                    sourceComponent: card.editing ? editorComponent : card.language === "YAML" && card.headerTitle.length > 0 ? yamlComponent : card.isToc ? tocComponent : card.language === "Markdown" ? markdownComponent : card.isMermaid ? mermaidComponent : codeComponent
                }
            }

            // ---------------------------------------------------------------- model elements
            Item {
                id: modelClip

                Layout.fillWidth: true
                implicitHeight: card.modelExpanded && card.elementCount > 0 ? Math.min(tree.contentHeight, 448) + 2 * Theme.spacingS + 1 : 0
                clip: true

                Behavior on implicitHeight {
                    NumberAnimation {
                        duration: Theme.durationShort4
                        easing.type: Easing.BezierSpline
                        easing.bezierCurve: Theme.easingStandard
                    }
                }

                Rectangle {
                    id: modelSeparator
                    x: Theme.spacingL
                    width: parent.width - 2 * Theme.spacingL
                    height: 1
                    color: Theme.outlineVariant
                }

                TreeView {
                    id: tree

                    x: Theme.spacingL
                    y: Theme.spacingS + 1
                    width: parent.width - 2 * Theme.spacingL
                    height: Math.min(contentHeight, 448)
                    clip: true
                    model: card.elementTree
                    boundsBehavior: Flickable.StopAtBounds
                    // Without own scrolling, wheel events go on to the list of cards.
                    interactive: contentHeight > height
                    columnWidthProvider: () => tree.width
                    ScrollBar.vertical: ScrollBar { }

                    // The current row carries the keyboard focus (arrow keys); it is shown with the focus ring.
                    selectionModel: ItemSelectionModel { }
                    activeFocusOnTab: true
                    // The focus ring is for the keyboard only: a mouse or touch press hides it until the next key or Tab.
                    property bool keyboardFocus: false
                    Keys.onPressed: keyboardFocus = true
                    TapHandler {
                        acceptedButtons: Qt.AllButtons
                        onPressedChanged: if (pressed) tree.keyboardFocus = false
                    }
                    onActiveFocusChanged: {
                        if (activeFocus)
                            keyboardFocus = true
                        // Keyboard focus is always visible: without a current row the first one becomes current.
                        if (activeFocus && !selectionModel.currentIndex.valid && rows > 0)
                            selectionModel.setCurrentIndex(index(0, 0), ItemSelectionModel.ClearAndSelect)
                    }
                    // TreeView consumes Tab itself, which would trap the keyboard focus in the tree.
                    Keys.onTabPressed: event => {
                        nextItemInFocusChain(true).forceActiveFocus(Qt.TabFocusReason)
                        event.accepted = true
                    }
                    Keys.onBacktabPressed: event => {
                        nextItemInFocusChain(false).forceActiveFocus(Qt.BacktabFocusReason)
                        event.accepted = true
                    }

                    Component.onCompleted: expandRecursively()

                    // The tree is rebuilt after every parser run; show all of it.
                    Connections {
                        target: card.elementTree

                        function onModelReset() {
                            // Deferred, so the TreeView has processed the reset itself first. The reset dropped the selection:
                            // the node of the current search hit is selected again.
                            Qt.callLater(() => {
                                tree.expandRecursively()
                                card._selectSearchNode()
                            })
                        }
                    }

                    delegate: TreeViewDelegate {
                        id: node

                        required property string elementType
                        required property string name

                        implicitHeight: card.treeRowHeight
                        hoverEnabled: true
                        indentation: Theme.spacingL
                        highlighted: tree.selectionModel.currentIndex.valid && tree.rowAtIndex(tree.selectionModel.currentIndex) === node.row
                        background: ListItemBackground { focused: tree.activeFocus && tree.keyboardFocus && node.highlighted }
                        onClicked: {
                            tree.selectionModel.setCurrentIndex(tree.index(node.row, 0), ItemSelectionModel.ClearAndSelect)
                            tree.forceActiveFocus()
            tree.keyboardFocus = false
                        }

                        TapHandler {
                            acceptedButtons: Qt.RightButton
                            onTapped: nodeMenu.popup()
                        }

                        AppMenu {
                            id: nodeMenu

                            MenuItem {
                                text: qsTr("Copy")
                                icon.source: Theme.iconCopy
                                onTriggered: card.copyText(node.name.length > 0 ? node.elementType + " " + node.name : node.elementType)
                            }
                        }

                        contentItem: RowLayout {
                            spacing: Theme.spacingS
                            Label {
                                text: node.elementType
                                color: node.highlighted ? Theme.textOnSecondaryContainer : Theme.textOnSurfaceVariant
                                font: Theme.typeBodyMedium
                            }
                            Label {
                                Layout.fillWidth: true
                                visible: node.name.length > 0
                                text: node.name
                                elide: Text.ElideRight
                                font: Theme.typeBodyLarge
                                color: node.highlighted ? Theme.textOnSecondaryContainer : Theme.textOnSurface
                            }
                            Item { Layout.fillWidth: node.name.length === 0 }
                        }
                    }
                }
            }
        }
    }

    AppMenu {
        id: actionMenu

        AppMenu {
            title: qsTr("Insert above")
            Repeater {
                model: Theme.languages
                MenuItem {
                    required property string modelData
                    text: modelData
                    onTriggered: card.insertRequested(card.row, modelData)
                }
            }
        }
        AppMenu {
            title: qsTr("Insert below")
            Repeater {
                model: Theme.languages
                MenuItem {
                    required property string modelData
                    text: modelData
                    onTriggered: card.insertRequested(card.row + 1, modelData)
                }
            }
        }
    }

    // ---------------------------------------------------------------- preview components
    Component {
        id: yamlComponent

        ColumnLayout {
            spacing: 2

            Label {
                Layout.fillWidth: true
                text: card.headerTitle
                wrapMode: Text.Wrap
                lineHeightMode: Text.FixedHeight
                lineHeight: Theme.lineHeightHeadlineSmall
                font: Theme.typeHeadlineSmall
                color: Theme.textOnSurface
            }
            Label {
                Layout.fillWidth: true
                visible: card.headerAuthor.length > 0
                text: qsTr("Author: %1").arg(card.headerAuthor)
                color: Theme.textOnSurfaceVariant
            }
            TapHandler {
                onDoubleTapped: card.startEdit()
            }
        }
    }

    Component {
        id: tocComponent

        ColumnLayout {
            spacing: Theme.spacingXs

            Label {
                Layout.fillWidth: true
                text: qsTr("Table of contents")
                wrapMode: Text.Wrap
                lineHeightMode: Text.FixedHeight
                lineHeight: Theme.lineHeightTitleMedium
                font: Theme.typeTitleMedium
                color: Theme.textOnSurface
            }
            Repeater {
                model: card.tableOfContents

                // Link-like control: reachable with Tab, activated with Enter or Space.
                AbstractButton {
                    id: tocEntry

                    required property var modelData

                    Layout.fillWidth: true
                    // Deliberately below the 48 px touch target: the entries form an inline list of
                    // document links, so 32 px keeps the list compact while the whole row stays clickable.
                    implicitHeight: Math.max(Theme.spacingXxl, contentItem.implicitHeight)
                    leftPadding: (modelData.level - 1) * Theme.spacingL
                    padding: 0
                    hoverEnabled: true
                    text: modelData.title
                    focusPolicy: Qt.StrongFocus
                    Accessible.role: Accessible.Link
                    Keys.onReturnPressed: event => { tocEntry.click(); event.accepted = true }
                    Keys.onEnterPressed: event => { tocEntry.click(); event.accepted = true }
                    Accessible.name: text
                    onClicked: card.tocEntryActivated(tocEntry.modelData.row)
                    HoverHandler { cursorShape: Qt.PointingHandCursor }

                    background: Item {
                        FocusRing { active: tocEntry.visualFocus; shapeRadius: Theme.shapeExtraSmall }
                    }
                    contentItem: Label {
                        verticalAlignment: Text.AlignVCenter
                        text: tocEntry.text
                        wrapMode: Text.Wrap
                        lineHeightMode: Text.FixedHeight
                        lineHeight: Theme.lineHeightBodyMedium
                        font.pixelSize: Theme.typeBodyMedium.pixelSize
                        font.letterSpacing: Theme.typeBodyMedium.letterSpacing
                        font.weight: tocEntry.modelData.level === 1 ? Theme.typeTitleSmall.weight : Theme.typeBodyMedium.weight
                        font.underline: tocEntry.hovered || tocEntry.visualFocus
                        color: Theme.primary
                    }
                }
            }
            Label {
                Layout.fillWidth: true
                visible: card.tableOfContents.length === 0
                text: qsTr("No headings (levels 1–3) in this document.")
                wrapMode: Text.Wrap
                lineHeightMode: Text.FixedHeight
                lineHeight: Theme.lineHeightBodyMedium
                color: Theme.textOnSurfaceVariant
            }
            TapHandler {
                onDoubleTapped: card.startEdit()
            }
        }
    }

    // Markdown and the header of YAML rows show rendered text, whose positions do not match the positions of the hits in the
    // body: they are only scrolled to and flashed, the hits are not marked in the text.
    Component {
        id: markdownComponent

        TextEdit {
            id: markdownText
            readOnly: true
            selectByMouse: true
            selectionColor: Theme.primary
            selectedTextColor: Theme.textOnPrimary
            wrapMode: TextEdit.Wrap
            textFormat: card.body.length > 0 ? TextEdit.MarkdownText : TextEdit.PlainText
            text: card.body.length > 0 ? card.body : qsTr("Empty element. Double-click to edit.")
            color: card.body.length > 0 ? Theme.textOnSurface : Theme.textOnSurfaceVariant
            font.pixelSize: Theme.typeBodyMedium.pixelSize
            font.letterSpacing: Theme.typeBodyMedium.letterSpacing
            font.italic: card.body.length === 0
            onLinkActivated: link => Qt.openUrlExternally(link)

            // Inline code and code blocks in the code font; the importer would use the fixed font of the system.
            MarkdownCodeFont {
                textDocument: card.body.length > 0 ? markdownText.textDocument : null
                fontFamily: Theme.monoFamily
            }
            TapHandler {
                onDoubleTapped: card.startEdit()
            }
        }
    }

    Component {
        id: codeComponent

        RowLayout {
            spacing: Theme.spacingS

            LineNumberGutter {
                Layout.fillHeight: true
                Layout.preferredWidth: implicitWidth
                visible: card.body.length > 0
                target: codeText
                lineColors: card.problemLineColors(codeHighlighter.problemLines)
            }

            TextEdit {
                id: codeText
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                readOnly: true
                selectByMouse: true
                selectionColor: Theme.primary
                selectedTextColor: Theme.textOnPrimary
                wrapMode: TextEdit.Wrap
                textFormat: TextEdit.PlainText
                text: card.body.length > 0 ? card.body : qsTr("Empty element. Double-click to edit.")
                color: card.body.length > 0 ? Theme.textOnSurface : Theme.textOnSurfaceVariant
                font.family: card.body.length > 0 ? Theme.monoFamily : Qt.application.font.family
                font.pixelSize: Theme.typeCode.pixelSize
                font.italic: card.body.length === 0
                padding: 0

                // Also attached to text that is not code (YAML) while there are hits to mark; then without syntax colours.
                SysMLHighlighter {
                    id: codeHighlighter
                    textDocument: (Theme.isCode(card.language) || card.searchRanges.length > 0 || (card.isMermaid && card.problemMarks.length > 0))
                                  && card.body.length > 0 ? codeText.textDocument : null
                    darkTheme: Theme.dark
                    language: card.language
                    highlightSyntax: Theme.isCode(card.language)
                    searchRanges: card.searchRanges
                    currentSearchStart: card.currentSearchStart
                    searchColor: Theme.warningContainer
                    currentSearchColor: Theme.warning
                    currentSearchTextColor: Theme.textOnWarning
                    problemMarks: card.problemMarks
                    errorColor: Theme.errorUnderline
                    warningColor: Theme.warningUnderline
                }
                ProblemToolTip {
                    textItem: codeText
                    highlighter: codeHighlighter
                }
                TapHandler {
                    onDoubleTapped: card.startEdit()
                }

                Component.onCompleted: card.searchTextItem = codeText
                Component.onDestruction: {
                    if (card.searchTextItem === codeText)
                        card.searchTextItem = null
                }
            }
        }
    }

    // A Mermaid card: the diagram if it can be drawn; the text where there is something to show in it (errors, search
    // hits) or nothing to draw.
    Component {
        id: mermaidComponent

        ColumnLayout {
            id: mermaidView

            readonly property bool drawable: card.mermaidInfo.diagram === true
                                             && (card.mermaidInfo.errors === true || card.searchRanges.length === 0)
            readonly property bool sourceShown: !drawable || card.mermaidInfo.errors === true

            /** Text of the diagram for screen readers: its kind and, if it has one, its title. */
            readonly property string accessibleName: {
                const title = card.mermaidInfo.title ?? "";
                switch (card.mermaidInfo.kind) {
                case "class":
                    return title ? qsTr("Class diagram: %1").arg(title) : qsTr("Class diagram");
                case "state":
                    return title ? qsTr("State diagram: %1").arg(title) : qsTr("State diagram");
                case "flowchart":
                    return title ? qsTr("Flowchart: %1").arg(title) : qsTr("Flowchart");
                case "er":
                    return title ? qsTr("Entity relationship diagram: %1").arg(title)
                                 : qsTr("Entity relationship diagram");
                default:
                    return title ? qsTr("Sequence diagram: %1").arg(title) : qsTr("Sequence diagram");
                }
            }

            spacing: Theme.spacingS

            Loader {
                Layout.fillWidth: true
                active: mermaidView.sourceShown
                visible: active
                sourceComponent: codeComponent
            }

            Label {
                Layout.fillWidth: true
                visible: card.mermaidInfo.kind === "other"
                text: qsTr("This diagram type is not drawn yet.")
                wrapMode: Text.Wrap
                color: Theme.textOnSurfaceVariant
                font: Theme.typeBodySmall
            }

            // Takes the width of the card and gets its height from the scale of the diagram, never the other way round.
            // Wide diagrams are made smaller only as long as their text stays readable, the rest is scrolled sideways.
            Flickable {
                id: diagramArea

                readonly property real smallestFactor: 0.8
                readonly property real factor: width > 0 && diagram.implicitWidth > width
                                               ? Math.max(smallestFactor, width / diagram.implicitWidth) : 1
                readonly property bool scrollable: diagram.width > width

                Layout.fillWidth: true
                visible: mermaidView.drawable
                implicitHeight: diagram.height + (scrollable ? sideBar.implicitHeight + Theme.spacingS : 0)
                contentWidth: Math.max(width, diagram.width)
                contentHeight: height
                clip: scrollable
                interactive: scrollable
                flickableDirection: Flickable.HorizontalFlick
                boundsBehavior: Flickable.StopAtBounds

                ScrollBar.horizontal: ScrollBar {
                    id: sideBar

                    policy: diagramArea.scrollable ? ScrollBar.AlwaysOn : ScrollBar.AlwaysOff
                }

                MermaidDiagram {
                    id: diagram

                    x: Math.max(0, Math.round((diagramArea.width - width) / 2))
                    width: Math.floor(implicitWidth * diagramArea.factor)
                    height: Math.ceil(implicitHeight * diagramArea.factor)
                    source: mermaidView.drawable ? card.body : ""
                    dark: Theme.dark
                    font: Theme.typeBodyMedium
                    backgroundColor: Theme.surface
                    textColor: Theme.textOnSurface
                    lineColor: Theme.textOnSurfaceVariant
                    participantColor: Theme.surfaceContainerHigh
                    participantBorderColor: Theme.outline
                    noteColor: Theme.warningContainer

                    Accessible.role: Accessible.Graphic
                    Accessible.name: mermaidView.accessibleName
                    Accessible.description: card.mermaidInfo.description ?? ""

                    TapHandler {
                        onDoubleTapped: card.startEdit()
                    }
                }
            }
        }
    }

    // ---------------------------------------------------------------- editor
    Component {
        id: editorComponent

        ColumnLayout {
            id: editor

            function commit() {
                card.commitRequested(area.text, languageBox.currentText);
                card._closeEditor();
            }

            spacing: Theme.spacingS

            /**
             * Selects the current text hit of the search in the editor. The selection does not take the focus, so the
             * search field keeps it while the user types there. Only while the text is the one the hits were found in.
             */
            function revealSearchHit() {
                const hits = card.search;
                if (!hits || hits.query === "" || card.currentSearchStart < 0 || area.text !== card.normalizedBody)
                    return;
                area.select(card.currentSearchStart, card.currentSearchStart + hits.currentLength);
            }

            /**
             * Gives the editor the marks of the card. Not a binding: the highlighter moves the marks while the user types.
             * They are only set while the text is the one they were found in, and only for code and Mermaid.
             */
            function applyProblemMarks() {
                const mermaid = languageBox.currentText === "Mermaid";
                // The marks of a Mermaid card make no sense in another language and the other way round.
                if (!(mermaid || Theme.isCode(languageBox.currentText)) || mermaid !== card.isMermaid
                        || card.problemMarks.length === 0)
                    editorHighlighter.problemMarks = [];
                else if (area.text === card.normalizedBody || area.text === card.body)
                    editorHighlighter.problemMarks = card.problemMarks;
            }

            Connections {
                target: card

                function onProblemMarksChanged() {
                    editor.applyProblemMarks();
                }
            }

            // A new parse result with the same places as before restores what editing has moved or removed.
            Connections {
                target: card.document

                function onProblemsChanged() {
                    editor.applyProblemMarks();
                }
            }

            Component.onCompleted: {
                applyProblemMarks();
                area.forceActiveFocus();
                area.cursorPosition = area.length;
                revealSearchHit();
            }

            Connections {
                target: card.search

                function onNavigated() {
                    editor.revealSearchHit();
                }

                function onQueryApplied() {
                    editor.revealSearchHit();
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: Theme.spacingS

                LineNumberGutter {
                    Layout.fillHeight: true
                    Layout.preferredWidth: implicitWidth
                    visible: languageBox.currentText !== "Markdown"
                    target: area
                    lineColors: card.problemLineColors(editorHighlighter.problemLines)
                }

                TextArea {
                    id: area

                    Layout.fillWidth: true
                    text: card.body
                    wrapMode: TextEdit.Wrap
                    selectByMouse: true
                    selectionColor: Theme.primary
                    selectedTextColor: Theme.textOnPrimary
                    font: languageBox.currentText === "Markdown" ? Theme.typeBodyMedium : Theme.typeCode
                    // Plain editor inside the card: no own container, outline or floating label. The placeholder of the
                    // Material style is a floating label, so a plain one is drawn below instead.
                    background: Item { }
                    topPadding: Theme.spacingS
                    bottomPadding: Theme.spacingS
                    leftPadding: 0
                    rightPadding: 0
                    persistentSelection: true
                    Component.onCompleted: card.searchTextItem = area
                    Component.onDestruction: {
                        if (card.searchTextItem === area)
                            card.searchTextItem = null
                    }
                    // Kept open but read-only while a background job works on the elements, so no typed text is lost.
                    readOnly: card.locked

                    Label {
                        x: area.leftPadding
                        y: area.topPadding
                        visible: area.text.length === 0 && area.preeditText.length === 0
                        text: qsTr("Write something…")
                        font: area.font
                        color: Theme.textOnSurfaceVariant
                    }

                    SysMLHighlighter {
                        id: editorHighlighter
                        // Mermaid: only the underlines, no syntax colours.
                        textDocument: Theme.isCode(languageBox.currentText) || languageBox.currentText === "Mermaid" ? area.textDocument : null
                        highlightSyntax: Theme.isCode(languageBox.currentText)
                        darkTheme: Theme.dark
                        language: languageBox.currentText
                        errorColor: Theme.errorUnderline
                        warningColor: Theme.warningUnderline
                    }

                    ProblemToolTip {
                        textItem: area
                        highlighter: editorHighlighter
                    }

                    // Suggestions of keywords, snippets and names (IDE style). Never takes the focus.
                    CompletionPopup {
                        id: completion

                        editor: area
                        document: card.document
                        language: languageBox.currentText
                        blocked: card.locked || !Theme.isCode(languageBox.currentText)
                    }

                    // Applies a result of CodeEditAssist with remove/insert, so the change stays in the undo stack.
                    function _applyEdit(result) {
                        if (result.removeEnd > result.removeStart)
                            area.remove(result.removeStart, result.removeEnd);
                        if (result.insert !== "")
                            area.insert(result.removeStart, result.insert);
                        if (result.selectionStart >= 0)
                            area.select(result.selectionStart, result.selectionEnd);
                        else
                            area.cursorPosition = result.cursor;
                    }

                    // Indentation, bracket pairs and Tab for SysMLv2/KerML. Returns true if the key was consumed.
                    function _assistCode(event) {
                        if (card.locked || !Theme.isCode(languageBox.currentText) || area.preeditText !== "")
                            return false;
                        // Shortcuts like Ctrl+Enter or Ctrl+Backspace keep their own meaning. Brackets are recognized by
                        // their text only: on many layouts (e.g. German) they need AltGr, which Windows reports as Ctrl+Alt,
                        // or Option on macOS, which is reported as Alt.
                        const command = (event.modifiers & (Qt.ControlModifier | Qt.AltModifier | Qt.MetaModifier)) !== 0;
                        const s = area.selectionStart;
                        const e = area.selectionEnd;
                        let result = null;
                        if (!command && (event.key === Qt.Key_Return || event.key === Qt.Key_Enter))
                            result = CodeEditAssist.newline(area.text, s, e);
                        else if (!command && event.key === Qt.Key_Backspace)
                            result = CodeEditAssist.backspace(area.text, s, e);
                        else if (!command && event.key === Qt.Key_Tab)
                            result = CodeEditAssist.indent(area.text, s, e);
                        else if (!command && event.key === Qt.Key_Backtab)
                            result = CodeEditAssist.outdent(area.text, s, e);
                        else if (event.text === "{" || event.text === "(" || event.text === "[")
                            result = CodeEditAssist.openBracket(area.text, s, e, event.text);
                        else if (event.text === "}" || event.text === ")" || event.text === "]")
                            result = CodeEditAssist.closeBracket(area.text, s, e, event.text);
                        if (result === null || !result.handled)
                            return false;
                        _applyEdit(result);
                        return true;
                    }

                    Keys.onPressed: event => {
                        // The suggestion list comes first: it takes the arrow keys, Enter, Tab and Esc while it is open.
                        if (completion.handleKey(event)) {
                            event.accepted = true;
                        } else if (_assistCode(event)) {
                            event.accepted = true;
                        } else if ((event.key === Qt.Key_Return || event.key === Qt.Key_Enter) && (event.modifiers & Qt.ControlModifier) && !card.locked) {
                            editor.commit();
                            event.accepted = true;
                        } else if (event.key === Qt.Key_Escape) {
                            card._closeEditor();
                            event.accepted = true;
                        }
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: Theme.spacingS

                Label {
                    text: qsTr("Language")
                    color: Theme.textOnSurfaceVariant
                }
                ComboBox {
                    id: languageBox
                    Layout.preferredWidth: 140
                    model: Theme.languages
                    currentIndex: Math.max(0, Theme.languages.indexOf(card.language))
                    Accessible.name: qsTr("Language")
                    onCurrentTextChanged: editor.applyProblemMarks()
                }
                Item {
                    Layout.fillWidth: true
                }
                Label {
                    text: qsTr("Ctrl+Enter to apply, Esc to cancel")
                    color: Theme.textOnSurfaceVariant
                    font: Theme.typeLabelSmall
                }
                TextButton {
                    text: qsTr("Cancel")
                    onClicked: card._closeEditor()
                }
                FilledButton {
                    text: qsTr("Done")
                    enabled: !card.locked
                    icon.source: Theme.iconDone
                    icon.width: Theme.iconSizeSmall
                    icon.height: Theme.iconSizeSmall
                    onClicked: editor.commit()
                }
            }
        }
    }
}
