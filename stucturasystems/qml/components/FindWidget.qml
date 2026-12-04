import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import StructuraSystems

// Find widget of one editor side: a small elevated card that floats over the top right corner of the editor (like the find
// widget of VS Code) with the query field, the search options, the hit counter, previous/next and a close button.
// It only shows and edits the state; the owner positions it (x, y, width), holds the DocumentSearchModel, binds `count` and
// `currentIndex` to it and reacts to the signals. While closed it is invisible and neither takes focus nor mouse events.
Pane {
    id: widget

    /** Whether the widget is open. */
    property bool shown: false
    /** The text of the field. It is kept while the widget is closed, so it is there again when it is opened. */
    property alias query: field.text
    property alias caseSensitive: caseToggle.checked
    property alias wholeWords: wordsToggle.checked
    /** Whether the model elements (name and type) are searched, too. */
    property alias includeElements: elementsToggle.checked
    /** Number of hits and index of the current one (-1 for none). */
    property int count: 0
    property int currentIndex: -1
    /** Vertical offset for the slide of opening and closing; the owner adds it to y. */
    property real slide: shown ? 0 : -12
    /** True while the keyboard focus is in the field. */
    readonly property bool fieldFocused: field.activeFocus
    /**
     * True for a query that has no hit. Like the counter text it only follows the search while the widget is open, so
     * the look stays as it was while the widget fades out (the query and the hits are cleared when it is closed).
     */
    property bool noResults: false
    property string counterText: ""
    /** The counter is dropped when the field would get too narrow (the room that is left for it, see _fieldMinimum). */
    readonly property bool counterVisible: width - _fixedWidth - _counterWidth - _gap >= _fieldMinimum

    readonly property int _toggleSize: 28
    readonly property int _buttonSize: 32
    readonly property int _gap: 2
    /** Room left and right of the row of controls. */
    readonly property int _horizontalMargins: Theme.spacingS + Theme.spacingXs
    readonly property int _counterWidth: 84
    readonly property int _fieldMinimum: 110
    /** Width of everything but the field and the counter: paddings, 3 toggles, 3 buttons and their gaps. */
    readonly property int _fixedWidth: _horizontalMargins + 3 * _toggleSize + 3 * _buttonSize + 6 * _gap

    signal nextRequested()
    signal previousRequested()
    /** Emitted when the user closes the widget (Esc or the close button); the owner gives the keyboard focus back. */
    signal closed()
    /** Emitted when the user presses something in the widget, so that the owner can make this editor side the active one. */
    signal activated()

    /** Opens the widget, puts the text into the field if there is one, and selects the text of the field. */
    function open(initialText) {
        shown = true
        if (initialText !== undefined && initialText !== "")
            field.text = initialText
        field.forceActiveFocus()
        field.selectAll()
    }

    function close() {
        if (!shown)
            return
        shown = false
        // Nothing of the widget keeps the keyboard focus while it fades out; the owner gives it back (see closed).
        field.focus = false
        closed()
    }

    opacity: shown ? 1 : 0
    visible: opacity > 0
    padding: 0
    implicitHeight: 44
    // The elevated surface of menus and the snackbar: container colour, corner radius and the shadow of the style.
    Material.elevation: 3
    Material.roundedScale: Theme.shapeMedium
    Material.background: Theme.surfaceContainer
    Accessible.role: Accessible.Pane
    Accessible.name: qsTr("Search in document")
    Keys.onEscapePressed: event => {
        widget.close()
        event.accepted = true
    }

    Binding {
        target: widget
        property: "noResults"
        value: field.text !== "" && widget.count === 0
        when: widget.shown
        restoreMode: Binding.RestoreNone
    }
    Binding {
        target: widget
        property: "counterText"
        value: field.text === "" ? "" : widget.count === 0 ? qsTr("No results") : qsTr("%1 of %2").arg(widget.currentIndex + 1).arg(widget.count)
        when: widget.shown
        restoreMode: Binding.RestoreNone
    }

    Behavior on opacity {
        NumberAnimation {
            duration: Theme.durationShort4
            easing.type: Easing.BezierSpline
            easing.bezierCurve: Theme.easingStandard
        }
    }
    Behavior on slide {
        NumberAnimation {
            duration: Theme.durationShort4
            easing.type: Easing.BezierSpline
            easing.bezierCurve: Theme.easingStandard
        }
    }

    // While the widget fades out it takes no input any more, but its look (shadow, colours) stays as it is.
    MouseArea {
        parent: widget
        z: 100
        anchors.fill: parent
        enabled: !widget.shown
        acceptedButtons: Qt.AllButtons
        hoverEnabled: true
        cursorShape: Qt.ArrowCursor
        onWheel: wheel => wheel.accepted = true
    }

    // The outline of the card, like the cards of the editor.
    Rectangle {
        parent: widget
        z: 2
        anchors.fill: parent
        radius: widget.Material.roundedScale
        color: "transparent"
        border.width: 1
        border.color: Theme.outlineVariant
    }

    // One of the options: a small toggle with a short text, as there are no icons for them.
    component OptionToggle: AbstractButton {
        id: toggle

        property string tip
        property bool underlined: false
        /** Whether the widget is open; a closed one takes no focus. */
        property bool active: false

        implicitWidth: 28
        implicitHeight: 28
        checkable: true
        hoverEnabled: true
        // The toggles and the buttons only take part in the Tab order and do not take the focus from the field when clicked.
        focusPolicy: active ? Qt.TabFocus : Qt.NoFocus
        Accessible.name: tip
        Accessible.checkable: true
        Accessible.checked: checked
        Keys.onReturnPressed: event => { toggle.toggle(); event.accepted = true }
        Keys.onEnterPressed: event => { toggle.toggle(); event.accepted = true }
        ToolTip.visible: hovered
        ToolTip.text: tip
        ToolTip.delay: Theme.tooltipDelay

        background: Rectangle {
            radius: Theme.shapeSmall
            color: toggle.checked ? Theme.secondaryContainer : "transparent"

            StateLayer {
                color: toggle.checked ? Theme.textOnSecondaryContainer : Theme.textOnSurfaceVariant
                hovered: toggle.enabled && toggle.hovered
                pressed: toggle.enabled && toggle.down
                focused: toggle.enabled && toggle.visualFocus
            }
            FocusRing { active: toggle.visualFocus }
        }
        contentItem: Label {
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            text: toggle.text
            font.pixelSize: Theme.typeLabelLarge.pixelSize
            font.weight: Theme.typeLabelLarge.weight
            font.underline: toggle.underlined
            color: toggle.checked ? Theme.textOnSecondaryContainer : Theme.textOnSurfaceVariant
        }
    }

    contentItem: Item {
        // Takes the clicks and the wheel on the widget so that they do not reach the cards underneath, and tells that this side
        // is used. Below the controls of the row. (It has to be in the content item: a child of the pane with a negative z gets
        // the events after the pane itself, which accepts them, and with z 0 it would cover the controls.)
        MouseArea {
            z: -1
            anchors.fill: parent
            acceptedButtons: Qt.AllButtons
            hoverEnabled: true
            cursorShape: Qt.ArrowCursor
            onPressed: widget.activated()
            onWheel: wheel => wheel.accepted = true
        }

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: Theme.spacingS
            anchors.rightMargin: Theme.spacingXs
            spacing: widget._gap

            TextField {
                id: field

                Layout.fillWidth: true
                Layout.minimumWidth: 64
                Layout.preferredHeight: 32
                Layout.alignment: Qt.AlignVCenter
                // No placeholderText: the Material style floats it above the field. The hint is drawn below.
                font: Theme.typeBodyMedium
                topPadding: 0
                bottomPadding: 0
                leftPadding: Theme.spacingS
                rightPadding: Theme.spacingS
                verticalAlignment: TextInput.AlignVCenter
                selectByMouse: true
                selectionColor: Theme.primary
                selectedTextColor: Theme.textOnPrimary
                color: widget.noResults ? Theme.error : Theme.textOnSurface
                Accessible.name: qsTr("Search in document")
                Accessible.description: widget.noResults ? qsTr("No results") : ""

                // A compact field of its own: it stays inside the card (the Material outlined field is 56 px high).
                background: Rectangle {
                    implicitHeight: 32
                    radius: Theme.shapeSmall
                    color: Theme.surface
                    border.width: field.activeFocus || widget.noResults ? 2 : 1
                    border.color: widget.noResults ? Theme.error : field.activeFocus ? Theme.primary : Theme.outline
                }

                Label {
                    x: field.leftPadding
                    anchors.verticalCenter: parent.verticalCenter
                    visible: field.text === "" && field.preeditText === ""
                    text: qsTr("Find")
                    font: field.font
                    color: Theme.textOnSurfaceVariant
                }

                Keys.onPressed: event => {
                    if (event.key === Qt.Key_Escape) {
                        widget.close()
                        event.accepted = true
                    } else if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                        if (event.modifiers & Qt.ShiftModifier)
                            widget.previousRequested()
                        else
                            widget.nextRequested()
                        event.accepted = true
                    }
                }
            }

            OptionToggle {
                id: caseToggle

                text: qsTr("Aa")
                tip: qsTr("Match case")
                active: widget.shown
                onPressed: widget.activated()
            }
            OptionToggle {
                id: wordsToggle

                text: qsTr("ab")
                underlined: true
                tip: qsTr("Whole words only")
                active: widget.shown
                onPressed: widget.activated()
            }
            OptionToggle {
                id: elementsToggle

                checked: true
                text: qsTr("{}")
                tip: qsTr("Search the names and types of the model elements")
                active: widget.shown
                onPressed: widget.activated()
            }

            Label {
                objectName: "counter"
                Layout.preferredWidth: widget._counterWidth
                Layout.maximumWidth: widget._counterWidth
                Layout.leftMargin: Theme.spacingXs
                visible: widget.counterVisible
                horizontalAlignment: Text.AlignRight
                elide: Text.ElideRight
                text: widget.counterText
                font: Theme.typeLabelLarge
                color: widget.noResults ? Theme.error : Theme.textOnSurfaceVariant
                Accessible.role: Accessible.StaticText
                Accessible.name: text
            }

            IconToolButton {
                implicitWidth: widget._buttonSize
                implicitHeight: widget._buttonSize
                containerSize: 28
                iconSize: Theme.iconSizeSmall
                focusPolicy: widget.shown ? Qt.TabFocus : Qt.NoFocus
                iconSource: Theme.iconMoveUp
                tip: qsTr("Previous result (Shift+F3)")
                enabled: widget.count > 0
                onPressed: widget.activated()
                onClicked: widget.previousRequested()
            }
            IconToolButton {
                implicitWidth: widget._buttonSize
                implicitHeight: widget._buttonSize
                containerSize: 28
                iconSize: Theme.iconSizeSmall
                focusPolicy: widget.shown ? Qt.TabFocus : Qt.NoFocus
                iconSource: Theme.iconMoveDown
                tip: qsTr("Next result (F3)")
                enabled: widget.count > 0
                onPressed: widget.activated()
                onClicked: widget.nextRequested()
            }
            IconToolButton {
                implicitWidth: widget._buttonSize
                implicitHeight: widget._buttonSize
                containerSize: 28
                iconSize: Theme.iconSizeSmall
                focusPolicy: widget.shown ? Qt.TabFocus : Qt.NoFocus
                iconSource: Theme.iconClose
                tip: qsTr("Close search (Esc)")
                onPressed: widget.activated()
                onClicked: widget.close()
            }
        }
    }
}
