import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import StructuraSystems

// Edits one element of the diagram: name, id (short name), type, multiplicity, value and prefixes (e.g. "derived
// #measurable"), for actions the perform style, for constraints and calculations the expression (and assert /
// require / assume), for requirements, use cases and verifications their text (doc); other statements kept as text
// are edited as text. Usages may redefine inherited features (":>> eng", "part redefines cyl[4];"), actions may
// send, accept, assign, terminate or be an if / while / loop / for, states may be parallel.
Dialog {
    id: dialog

    property DiagramController controller
    property string elementId
    property string inheritedIn
    property var details: ({})
    /** A connection drawn as box ("connection c : C { end part end1 ::> part1; }"): edited in a form. */
    readonly property bool connectionBox: details.isConnectionBox === true
    /** The prefixes of the standard switched on ("abstract": true, ...). */
    property var flags: ({})

    /** The prefixes in the order of the textual notation: variant, end, direction, derived, abstract / variation,
        constant, ref, individual, then the further ones (#metadata, ...). */
    function composedPrefixes() {
        let words = []
        for (const word of ["variant", "end"])
            if (flags[word] === true)
                words.push(word)
        if (directionBox.visible && directionBox.currentIndex > 0)
            words.push(directionBox.currentText)
        for (const word of ["derived", "abstract", "variation", "constant", "ref", "individual"])
            if (flags[word] === true)
                words.push(word)
        const further = prefixField.text.trim()
        if (further.length > 0)
            words.push(further)
        return words.join(" ")
    }

    function setFlag(word, on) {
        let copy = Object.assign({}, flags)
        copy[word] = on
        // the standard: abstract or variation
        if (on && word === "abstract")
            copy["variation"] = false
        if (on && word === "variation")
            copy["abstract"] = false
        flags = copy
    }

    function openFor(id, context) {
        elementId = id
        // "^port2" opened in Part2: declared in Part1, inherited by Part2 - say so, offer to redefine it there
        inheritedIn = context !== undefined && context.length > 0 && controller.isInheritedEntry(context, id) ? context : ""
        details = controller.elementDetails(id)
        if (details.name === undefined)
            return
        nameField.text = details.name
        typeField.reset(details.typeName)
        portModel.clear()
        if (details.hasPorts === true) {
            for (const port of details.ports)
                portModel.append({ portId: port.id, portName: port.name, portType: port.typeName,
                                   portMultiplicity: port.multiplicity || "", createType: true })
        }
        multiplicityField.text = details.multiplicity
        valueField.text = details.value
        flags = Object.assign({}, details.prefixFlags !== undefined ? details.prefixFlags : {})
        prefixField.text = details.otherPrefixes !== undefined ? details.otherPrefixes : details.prefixes
        directionBox.currentIndex = Math.max(0, ["", "in", "out", "inout"].indexOf(details.direction !== undefined ? details.direction : ""))
        orderedCheck.checked = details.ordered === true
        nonuniqueCheck.checked = details.nonunique === true
        specializesField.text = details.specializations !== undefined ? details.specializations : ""
        referencesField.text = details.references !== undefined ? details.references : ""
        enumKeywordCheck.checked = details.enumKeyword !== false
        enumValueField.text = details.enumValue !== undefined ? details.enumValue : ""
        enumUnitField.text = details.enumUnit !== undefined ? details.enumUnit : ""
        referencesKeywordBox.currentIndex = details.referencesKeyword === "::>" ? 1 : 0
        specializationKeywordBox.currentIndex = details.specializationKeyword !== undefined &&
                                                details.specializationKeyword !== ":>" ? 1 : 0
        referenceCheck.checked = details.referenceAction
        roleBox.currentIndex = Math.max(0, ["entry", "do", "exit", "action"].indexOf(details.role))
        textArea.text = details.text
        expressionArea.text = details.expression
        assertCheck.checked = details.assertion === true
        shortNameField.text = details.shortName !== undefined ? details.shortName : ""
        docArea.text = details.doc !== undefined ? details.doc : ""
        constraintRoleBox.currentIndex = Math.max(0, constraintRoleBox.roles.indexOf(details.constraintRole))
        redefinesField.text = details.redefines !== undefined ? details.redefines : ""
        redefinitionKeywordBox.currentIndex = details.redefinitionKeyword === "redefines" ? 1 : 0
        nameFromRedefinitionCheck.checked = details.nameFromRedefinition === true
        formBox.currentIndex = Math.max(0, formBox.forms.indexOf(details.actionForm))
        clauseField.text = details.actionClause !== undefined ? details.actionClause : ""
        untilField.text = details.until !== undefined ? details.until : ""
        parallelCheck.checked = details.parallel === true
        targetField.text = details.target !== undefined ? details.target : ""
        aboutField.text = details.about !== undefined ? details.about : ""
        errorLabel.text = ""
        if (details.isConnectionBox === true) {
            connectionNameField.text = details.connectionName
            connectionTypeBox.editText = details.connectionType
            endModel.clear()
            for (const end of details.connectionEnds)
                endModel.append({ endRole: end.role, endTarget: end.target, endMultiplicity: end.multiplicity })
            furtherArea.text = details.connectionFurther
            asLineCheck.checked = false
        }
        open()
        if (details.isConnectionBox === true) {
            connectionNameField.forceActiveFocus()
        } else if (details.isTextual) {
            textArea.forceActiveFocus()
        } else {
            nameField.forceActiveFocus()
            nameField.selectAll()
        }
    }

    /** A free name for a new port: port1, port2, ... (not one it inherits: that one would be redefined) */
    function newPortName() {
        let taken = {}
        for (let i = 0; i < portModel.count; ++i)
            taken[portModel.get(i).portName] = true
        for (const name of controller.inheritedNames(elementId))
            taken[name] = true
        let n = 1
        while (taken["port" + n])
            ++n
        return "port" + n
    }

    function apply() {
        let values = {
            name: nameField.text,
            typeName: typeField.text,
            createType: typeField.createsType,
            multiplicity: multiplicityField.text,
            value: valueField.text,
            prefixes: dialog.composedPrefixes(),
            referenceAction: referenceCheck.checked
        }
        if (details.hasPorts === true) {
            let ports = []
            for (let i = 0; i < portModel.count; ++i) {
                const port = portModel.get(i)
                ports.push({ id: port.portId, name: port.portName, typeName: port.portType,
                             multiplicity: port.portMultiplicity,
                             createType: port.createType && controller.portTypeStatus(port.portType).known === false })
            }
            values.ports = ports
        }
        if (details.hasExpression)
            values.expression = expressionArea.text
        if (details.isConstraintUsage && details.inRequirement === true)
            values.constraintRole = constraintRoleBox.roles[constraintRoleBox.currentIndex]
        else if (details.isConstraintUsage)
            values.assertion = assertCheck.checked
        if (details.hasShortName)
            values.shortName = shortNameField.text
        if (details.hasDoc)
            values.doc = docArea.text
        if (details.stateAction)
            values.role = ["entry", "do", "exit", "action"][roleBox.currentIndex]
        if (details.hasMultiplicity) {
            values.ordered = orderedCheck.checked
            values.nonunique = nonuniqueCheck.checked
        }
        if (details.isEnumValue) {
            values.enumKeyword = enumKeywordCheck.checked
            values.enumValue = enumValueField.text
            values.enumUnit = enumUnitField.text
        }
        if (details.hasReferences) {
            values.references = referencesField.text
            values.referencesKeyword = referencesKeywordBox.currentText
        }
        if (details.hasSpecializations) {
            values.specializes = specializesField.text
            values.specializationKeyword = specializationKeywordBox.currentText
        }
        if (details.hasRedefinitions) {
            values.redefines = redefinesField.text
            values.redefinitionKeyword = redefinitionKeywordBox.currentText
            values.nameFromRedefinition = nameFromRedefinitionCheck.checked
        }
        if (details.isActionUsage) {
            values.actionForm = formBox.forms[formBox.currentIndex]
            values.actionClause = clauseField.text
            values.until = untilField.text
        }
        if (details.isState)
            values.parallel = parallelCheck.checked
        if (details.hasTarget)
            values.target = targetField.text
        if (details.hasAbout)
            values.about = aboutField.text
        if (details.isConnectionBox === true) {
            let ends = []
            for (let i = 0; i < endModel.count; ++i) {
                const end = endModel.get(i)
                ends.push({ role: end.endRole, target: end.endTarget, multiplicity: end.endMultiplicity })
            }
            commit({ connectionBox: true, name: connectionNameField.text, typeName: connectionTypeBox.editText,
                     ends: ends, further: furtherArea.text, asLine: asLineCheck.checked })
            return
        }
        if (details.isTextual) {
            commit({ text: textArea.text })
            return
        }
        // changes beyond this element (renamed references, the declaring element, redefinitions, deleted ports): asked first
        const impact = controller.editImpact(elementId, values, inheritedIn)
        if (impact.items !== undefined && impact.items.length > 0) {
            impactDialog.values = values
            impactDialog.items = impact.items
            impactDialog.renames = impact.renames === true
            renameReferencesCheck.checked = true
            impactDialog.open()
            return
        }
        commit(values)
    }

    function commit(values) {
        const error = controller.updateElement(elementId, values)
        if (error.length > 0)
            errorLabel.text = error
        else
            close()
    }

    parent: Overlay.overlay
    anchors.centerIn: parent
    modal: true
    width: details.isTextual === true || details.hasExpression === true || details.hasDoc === true || details.hasPorts === true ? 620 : 560
    title: qsTr("Edit %1").arg(details.kindLabel !== undefined ? details.kindLabel : "")

    footer: DialogFooter {
        Button {
            text: qsTr("Cancel")
            flat: true
            onClicked: dialog.reject()
        }
        Button {
            // an inherited feature: the changes go to where it is declared - said on the button
            text: dialog.inheritedIn.length > 0
                  ? qsTr("Apply to %1").arg(dialog.controller.declaredIn(dialog.elementId)) : qsTr("Apply")
            highlighted: true
            onClicked: dialog.apply()
        }
    }

    // the content never wider than the dialog: otherwise it sticks out of the white background
    GridLayout {
        width: dialog.availableWidth
        implicitWidth: dialog.availableWidth
        columns: 2
        columnSpacing: 12
        rowSpacing: 8

        // an inherited feature: what is changed here is changed where it is declared (and in all that inherit it);
        // its own one in the node it was chosen in is its redefinition ("port :>> port2;", no '^' any more)
        Rectangle {
            Layout.columnSpan: 2
            Layout.fillWidth: true
            Layout.preferredHeight: inheritedColumn.implicitHeight + 16
            visible: dialog.inheritedIn.length > 0
            radius: 6
            color: Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, 0.10)
            border.color: Theme.accent
            border.width: 1

            ColumnLayout {
                id: inheritedColumn

                anchors.fill: parent
                anchors.margins: 8
                spacing: 6
                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: dialog.inheritedIn.length > 0
                          ? qsTr("Inherited (^) from %1: changes here change it there and wherever it is inherited.")
                                .arg(dialog.controller.declaredIn(dialog.elementId))
                          : ""
                }
                Button {
                    objectName: "redefineHereButton"
                    text: dialog.inheritedIn.length > 0
                          ? qsTr("Redefine in %1 instead (:>>)").arg(dialog.controller.elementName(dialog.inheritedIn))
                          : ""
                    onClicked: {
                        const node = dialog.inheritedIn
                        const inherited = dialog.elementId
                        const error = dialog.controller.redefineInherited(node, inherited)
                        if (error.length > 0) {
                            dialog.controller.statusMessage(error)
                            return
                        }
                        const own = dialog.controller.redefiningFeature(node, inherited)
                        if (own.length > 0)
                            dialog.openFor(own, "")
                        else
                            dialog.close()
                    }
                }
            }
        }

        // Statement kept as text (constraint, function, ...)
        ScrollView {
            Layout.columnSpan: 2
            Layout.fillWidth: true
            Layout.preferredHeight: 260
            visible: dialog.details.isTextual === true && !dialog.connectionBox

            TextArea {
                id: textArea
                font.family: Theme.monoFamily
                font.pixelSize: 13
                wrapMode: TextEdit.NoWrap
                selectByMouse: true
                Accessible.name: qsTr("SysML text")
            }
        }

        Label {
            visible: dialog.details.isTextual !== true && dialog.details.anonymous !== true
            text: qsTr("Name")
            color: Theme.textSecondary
        }
        TextField {
            id: nameField
            visible: dialog.details.isTextual !== true && dialog.details.anonymous !== true
            enabled: !nameFromRedefinitionCheck.checked
            Layout.fillWidth: true
            placeholderText: dialog.details.mayBeUnnamed === true ? qsTr("optional") : ""
            onAccepted: dialog.apply()
            Accessible.name: qsTr("Name")
        }

        // an enumerated value (8.2.2.8: EnumeratedValue = 'enum'? Usage): "enum red;", "enum = 60 [mm];", "= 60 [mm];"
        Label {
            visible: dialog.details.isEnumValue === true
            text: qsTr("Value")
            color: Theme.textSecondary
        }
        RowLayout {
            visible: dialog.details.isEnumValue === true
            Layout.fillWidth: true
            spacing: 6
            Label {
                text: "="
                color: Theme.textSecondary
            }
            TextField {
                id: enumValueField
                objectName: "enumValueField"
                Layout.fillWidth: true
                placeholderText: qsTr("optional, e.g. 60")
                onAccepted: dialog.apply()
                Accessible.name: qsTr("Value")
            }
            Label {
                text: qsTr("Unit")
                color: Theme.textSecondary
            }
            TextField {
                id: enumUnitField
                objectName: "enumUnitField"
                Layout.preferredWidth: 110
                placeholderText: "mm, SI::kg"
                onAccepted: dialog.apply()
                Accessible.name: qsTr("Unit")
            }
        }
        Item {
            visible: dialog.details.isEnumValue === true
            implicitWidth: 1
            implicitHeight: 1
        }
        CheckBox {
            id: enumKeywordCheck
            objectName: "enumKeywordCheck"
            visible: dialog.details.isEnumValue === true
            text: qsTr("Write the keyword enum (\"enum red;\" instead of \"red;\")")
        }

        // short name: requirement <'1.1'> vehicleMass
        Label {
            visible: dialog.details.hasShortName === true
            text: qsTr("Id")
            color: Theme.textSecondary
        }
        TextField {
            id: shortNameField
            objectName: "shortNameField"
            visible: dialog.details.hasShortName === true
            Layout.fillWidth: true
            placeholderText: qsTr("optional, e.g. R1 or 1.2")
            onAccepted: dialog.apply()
            Accessible.name: qsTr("Id (short name)")
        }

        Label {
            visible: dialog.details.typed === true
            text: qsTr("Type")
            color: Theme.textSecondary
        }
        TypeField {
            id: typeField
            objectName: "typeField"
            visible: dialog.details.typed === true
            Layout.fillWidth: true
            placeholderText: dialog.details.typePlaceholder !== undefined ? dialog.details.typePlaceholder : ""
            suggest: text => dialog.controller ? dialog.controller.typeSuggestions(dialog.elementId, text) : []
            check: text => dialog.controller ? dialog.controller.typeStatus(dialog.elementId, text) : ({ known: true })
            onAccepted: dialog.apply()
        }

        // a connection as box (table 11): name, its connection def, its ends - "end [m] part role ::> target;"
        Label {
            visible: dialog.connectionBox
            text: qsTr("Name")
            color: Theme.textSecondary
        }
        TextField {
            id: connectionNameField
            objectName: "connectionNameField"
            visible: dialog.connectionBox
            Layout.fillWidth: true
            placeholderText: qsTr("connection1")
            onAccepted: dialog.apply()
        }
        Label {
            visible: dialog.connectionBox
            text: qsTr("Definition")
            color: Theme.textSecondary
        }
        ComboBox {
            id: connectionTypeBox
            objectName: "connectionTypeBox"
            visible: dialog.connectionBox
            Layout.fillWidth: true
            editable: true
            model: dialog.details.connectionDefinitions !== undefined ? dialog.details.connectionDefinitions : []
            ToolTip.visible: hovered
            ToolTip.text: qsTr("The connection def it is defined by (optional); its ends name the ends here")
        }
        Label {
            visible: dialog.connectionBox
            Layout.alignment: Qt.AlignTop
            Layout.topMargin: 10
            text: qsTr("Ends")
            color: Theme.textSecondary
        }
        ColumnLayout {
            visible: dialog.connectionBox
            Layout.fillWidth: true
            spacing: 4

            ListModel {
                id: endModel
            }
            ListView {
                objectName: "connectionEndList"
                Layout.fillWidth: true
                Layout.preferredHeight: Math.min(contentHeight, 240)
                visible: endModel.count > 0
                clip: true
                spacing: 4
                boundsBehavior: Flickable.StopAtBounds
                model: endModel
                ScrollIndicator.vertical: ScrollIndicator {}

                delegate: RowLayout {
                    id: endRow

                    required property int index
                    required property string endRole
                    required property string endTarget
                    required property string endMultiplicity

                    width: ListView.view.width
                    spacing: 6

                    TextField {
                        Layout.preferredWidth: 100
                        text: endRow.endRole
                        placeholderText: qsTr("role")
                        Accessible.name: qsTr("Name of the end")
                        ToolTip.visible: hovered
                        ToolTip.text: qsTr("The name of the end (from the connection def)")
                        onTextEdited: endModel.setProperty(endRow.index, "endRole", text)
                    }
                    Label {
                        text: "::>"
                        color: Theme.textSecondary
                    }
                    ComboBox {
                        // (filled first: the model would otherwise write its first entry into the end)
                        property bool ready: false

                        Layout.fillWidth: true
                        editable: true
                        model: dialog.details.connectionCandidates !== undefined ? dialog.details.connectionCandidates : []
                        Accessible.name: qsTr("What the end connects")
                        Component.onCompleted: {
                            const at = find(endRow.endTarget)
                            currentIndex = at
                            editText = endRow.endTarget
                            ready = true
                        }
                        onEditTextChanged: if (ready && editText !== endRow.endTarget) endModel.setProperty(endRow.index, "endTarget", editText)
                    }
                    TextField {
                        Layout.preferredWidth: 64
                        text: endRow.endMultiplicity
                        placeholderText: qsTr("mult.")
                        Accessible.name: qsTr("Multiplicity of the end")
                        ToolTip.visible: hovered
                        ToolTip.text: qsTr("Multiplicity, e.g. 1, 0..1, 1..* (optional)")
                        onTextEdited: endModel.setProperty(endRow.index, "endMultiplicity", text)
                    }
                    ToolButton {
                        text: "\u2715"
                        Accessible.name: qsTr("Remove end")
                        onClicked: endModel.remove(endRow.index)
                    }
                }
            }
            Button {
                objectName: "addConnectionEndButton"
                text: qsTr("Add end")
                onClicked: {
                    const roles = dialog.controller.connectionEndRoles(dialog.elementId, connectionTypeBox.editText)
                    const n = endModel.count
                    endModel.append({ endRole: n < roles.length ? roles[n] : "end" + (n + 1), endTarget: "", endMultiplicity: "" })
                }
            }
            Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                font.pixelSize: 11
                color: Theme.textSecondary
                text: qsTr("Ends can also be added by drawing arrows from the box to the parts.")
            }
        }
        Label {
            visible: dialog.connectionBox
            Layout.alignment: Qt.AlignTop
            Layout.topMargin: 6
            text: qsTr("Further")
            color: Theme.textSecondary
        }
        ScrollView {
            visible: dialog.connectionBox
            Layout.fillWidth: true
            Layout.preferredHeight: 70
            TextArea {
                id: furtherArea
                font.family: Theme.monoFamily
                font.pixelSize: 12
                placeholderText: qsTr("optional, e.g. attribute :>> bandwidth = 100.0;")
                Accessible.name: qsTr("Further features of the connection")
            }
        }
        CheckBox {
            id: asLineCheck
            objectName: "connectionAsLineCheck"
            visible: dialog.connectionBox
            Layout.columnSpan: 2
            text: qsTr("Show as line (connection ... connect a to b)")
        }

        // ports of a part (or port definition, item, ...): listed here, connected in the diagram
        Label {
            visible: dialog.details.hasPorts === true
            Layout.alignment: Qt.AlignTop
            Layout.topMargin: 10
            text: qsTr("Ports")
            color: Theme.textSecondary
        }
        ColumnLayout {
            visible: dialog.details.hasPorts === true
            Layout.fillWidth: true
            spacing: 4

            ListModel {
                id: portModel
            }
            ListView {
                id: portList

                objectName: "portList"
                Layout.fillWidth: true
                Layout.preferredHeight: Math.min(contentHeight, 240)
                visible: portModel.count > 0
                clip: true
                spacing: 4
                boundsBehavior: Flickable.StopAtBounds
                model: portModel
                ScrollIndicator.vertical: ScrollIndicator {}

                delegate: RowLayout {
                    id: portRow

                    required property int index
                    required property string portName
                    required property string portType
                    required property string portMultiplicity
                    required property bool createType

                    width: ListView.view.width
                    spacing: 6

                    TextField {
                        Layout.preferredWidth: 120
                        Layout.alignment: Qt.AlignTop
                        text: portRow.portName
                        placeholderText: qsTr("name")
                        Accessible.name: qsTr("Port name")
                        onTextEdited: portModel.setProperty(portRow.index, "portName", text)
                        onAccepted: dialog.apply()
                    }
                    TypeField {
                        Layout.fillWidth: true
                        Layout.alignment: Qt.AlignTop
                        text: portRow.portType
                        createType: portRow.createType
                        placeholderText: qsTr("type, e.g. FuelPort or ~FuelPort")
                        accessibleName: qsTr("Port type")
                        suggest: text => dialog.controller ? dialog.controller.portTypeSuggestions(text) : []
                        check: text => dialog.controller ? dialog.controller.portTypeStatus(text) : ({ known: true })
                        onTextChanged: if (text !== portRow.portType) portModel.setProperty(portRow.index, "portType", text)
                        onCreateTypeChanged: if (createType !== portRow.createType) portModel.setProperty(portRow.index, "createType", createType)
                        onAccepted: dialog.apply()
                    }
                    // "port port6 : PortDef6 [*];" (the multiplicity without brackets, as for the element)
                    TextField {
                        Layout.preferredWidth: 64
                        Layout.alignment: Qt.AlignTop
                        text: portRow.portMultiplicity
                        placeholderText: qsTr("1..*")
                        Accessible.name: qsTr("Port multiplicity")
                        ToolTip.visible: hovered
                        ToolTip.text: qsTr("Multiplicity, e.g. 1, 0..1, 1..*, *")
                        onTextEdited: portModel.setProperty(portRow.index, "portMultiplicity", text)
                        onAccepted: dialog.apply()
                    }
                    ToolButton {
                        Layout.alignment: Qt.AlignTop
                        text: "\u2715"
                        Accessible.name: qsTr("Remove port")
                        ToolTip.visible: hovered
                        ToolTip.text: qsTr("Remove the port (and its connections)")
                        onClicked: portModel.remove(portRow.index)
                    }
                }
            }
            Button {
                objectName: "addPortButton"
                flat: true
                text: qsTr("+ Add port")
                onClicked: {
                    portModel.append({ portId: "", portName: dialog.newPortName(), portType: "", portMultiplicity: "",
                                       createType: true })
                    portList.positionViewAtEnd()
                }
            }
        }

        Label {
            visible: dialog.details.hasMultiplicity === true
            text: qsTr("Multiplicity")
            color: Theme.textSecondary
        }
        TextField {
            id: multiplicityField
            visible: dialog.details.hasMultiplicity === true
            Layout.fillWidth: true
            placeholderText: "6, 0..1, 1..*"
            onAccepted: dialog.apply()
            Accessible.name: qsTr("Multiplicity")
        }
        // after the multiplicity: "[1..*] ordered nonunique"
        Item {
            visible: dialog.details.hasMultiplicity === true
            implicitWidth: 1
            implicitHeight: 1
        }
        RowLayout {
            visible: dialog.details.hasMultiplicity === true
            Layout.fillWidth: true
            spacing: 12
            CheckBox {
                id: orderedCheck
                objectName: "orderedCheck"
                text: "ordered"
            }
            CheckBox {
                id: nonuniqueCheck
                objectName: "nonuniqueCheck"
                text: "nonunique"
            }
        }

        // what it specializes: ":> part1" / "subsets part1" (usage), ":> PartDef1" / "specializes PartDef1" (definition)
        Label {
            visible: dialog.details.hasSpecializations === true
            text: dialog.details.specializationWord === "specializes" ? qsTr("Specializes") : qsTr("Subsets")
            color: Theme.textSecondary
        }
        RowLayout {
            visible: dialog.details.hasSpecializations === true
            Layout.fillWidth: true
            spacing: 6

            ComboBox {
                id: specializationKeywordBox
                objectName: "specializationKeywordBox"
                Layout.preferredWidth: 130
                model: [":>", dialog.details.specializationWord !== undefined ? dialog.details.specializationWord : "subsets"]
            }
            TextField {
                id: specializesField
                objectName: "specializesField"
                Layout.fillWidth: true
                placeholderText: dialog.details.specializationWord === "specializes" ? qsTr("optional, e.g. PartDef1")
                                                                                     : qsTr("optional, e.g. part1 or Vehicle::mass")
                onAccepted: dialog.apply()
                Accessible.name: dialog.details.specializationWord === "specializes" ? qsTr("Specialized definitions")
                                                                                     : qsTr("Subsetted features")
            }
        }

        // reference subsetting: "part p references q;", "::> q" (7.6.3)
        Label {
            visible: dialog.details.hasReferences === true
            text: qsTr("References")
            color: Theme.textSecondary
        }
        RowLayout {
            visible: dialog.details.hasReferences === true
            Layout.fillWidth: true
            spacing: 6

            ComboBox {
                id: referencesKeywordBox
                objectName: "referencesKeywordBox"
                Layout.preferredWidth: 130
                model: ["references", "::>"]
            }
            TextField {
                id: referencesField
                objectName: "referencesField"
                Layout.fillWidth: true
                placeholderText: qsTr("optional, e.g. part1 or vehicle.engine")
                onAccepted: dialog.apply()
                Accessible.name: qsTr("Referenced feature")
            }
        }

        // redefinition of inherited features: "part smallEng : SmallEngine redefines eng;", ":>> mass = 2000.0;"
        Label {
            visible: dialog.details.hasRedefinitions === true
            text: qsTr("Redefines")
            color: Theme.textSecondary
        }
        RowLayout {
            visible: dialog.details.hasRedefinitions === true
            Layout.fillWidth: true
            spacing: 6

            ComboBox {
                id: redefinitionKeywordBox
                objectName: "redefinitionKeywordBox"
                Layout.preferredWidth: 130
                model: [":>>", "redefines"]
            }
            TextField {
                id: redefinesField
                objectName: "redefinesField"
                Layout.fillWidth: true
                placeholderText: qsTr("optional, e.g. eng or Vehicle::mass")
                onAccepted: dialog.apply()
                Accessible.name: qsTr("Redefined features")
            }
        }
        CheckBox {
            id: nameFromRedefinitionCheck
            objectName: "nameFromRedefinitionCheck"
            Layout.columnSpan: 2
            visible: dialog.details.hasRedefinitions === true
            enabled: redefinesField.text.trim().length > 0
            Layout.maximumWidth: dialog.availableWidth
            text: qsTr("No name of its own: named like the redefined feature (\"part :>> cyl[4];\")")
        }

        Label {
            visible: dialog.details.hasValue === true
            text: qsTr("Value")
            color: Theme.textSecondary
        }
        TextField {
            id: valueField
            visible: dialog.details.hasValue === true
            Layout.fillWidth: true
            placeholderText: "decodeFuelTrim(VariableA)"
            font.family: Theme.monoFamily
            onAccepted: dialog.apply()
            Accessible.name: qsTr("Value")
        }

        // the prefixes of the standard as switches, the direction of a feature, further ones (#metadata) as text
        Label {
            visible: dialog.details.isTextual !== true && dialog.details.prefixOptions !== undefined &&
                     dialog.details.prefixOptions.length > 0
            Layout.alignment: Qt.AlignTop
            Layout.topMargin: 10
            text: qsTr("Prefixes")
            color: Theme.textSecondary
        }
        Flow {
            visible: dialog.details.isTextual !== true && dialog.details.prefixOptions !== undefined &&
                     dialog.details.prefixOptions.length > 0
            Layout.fillWidth: true
            spacing: 4
            ComboBox {
                id: directionBox
                objectName: "directionBox"
                visible: dialog.details.hasDirection === true
                width: 110
                model: ["", "in", "out", "inout"]
                displayText: currentIndex === 0 ? qsTr("direction") : currentText
                Accessible.name: qsTr("Direction")
            }
            Repeater {
                model: dialog.details.prefixOptions !== undefined ? dialog.details.prefixOptions : []
                CheckBox {
                    required property string modelData
                    objectName: "prefix_" + modelData
                    text: modelData
                    checked: dialog.flags[modelData] === true
                    onToggled: dialog.setFlag(modelData, checked)
                }
            }
        }
        Label {
            visible: dialog.details.isTextual !== true
            text: dialog.details.prefixOptions !== undefined && dialog.details.prefixOptions.length > 0
                  ? qsTr("Further prefixes") : qsTr("Prefixes")
            color: Theme.textSecondary
        }
        TextField {
            id: prefixField
            visible: dialog.details.isTextual !== true
            Layout.fillWidth: true
            placeholderText: "#measurable"
            onAccepted: dialog.apply()
            Accessible.name: qsTr("Prefixes and metadata")
        }

        // import / alias / expose / render / filter: what follows the keyword
        Label {
            visible: dialog.details.hasTarget === true
            text: dialog.details.targetLabel !== undefined ? dialog.details.targetLabel : ""
            color: Theme.textSecondary
        }
        // a list of what the model has (an alias names an element that exists)
        TypeField {
            id: targetField
            objectName: "targetField"
            visible: dialog.details.hasTarget === true
            Layout.fillWidth: true
            canCreate: false
            accessibleName: qsTr("Target")
            placeholderText: dialog.details.targetPlaceholder !== undefined ? dialog.details.targetPlaceholder : ""
            suggest: text => dialog.controller ? dialog.controller.targetSuggestions(dialog.elementId, text) : []
            check: text => dialog.controller ? dialog.controller.targetStatus(dialog.elementId, text) : ({ known: true })
            onAccepted: dialog.apply()
        }
        // metadata: the annotated elements
        Label {
            visible: dialog.details.hasAbout === true
            text: qsTr("About")
            color: Theme.textSecondary
        }
        TextField {
            id: aboutField
            objectName: "aboutField"
            visible: dialog.details.hasAbout === true
            Layout.fillWidth: true
            placeholderText: qsTr("optional, e.g. vehicle::interior::seatBelt, vehicle::bodyAssy::bumper")
            onAccepted: dialog.apply()
            Accessible.name: qsTr("Annotated elements")
        }

        // what an action does: send / accept / assign / terminate, if / while / loop / for
        Label {
            visible: dialog.details.isActionUsage === true
            text: qsTr("Does")
            color: Theme.textSecondary
        }
        ComboBox {
            id: formBox

            readonly property var forms: ["action", "send", "accept", "assign", "terminate", "if", "while", "loop", "for"]

            objectName: "actionFormBox"
            visible: dialog.details.isActionUsage === true
            Layout.fillWidth: true
            model: [qsTr("nothing special (action)"), qsTr("send ... to / via ..."), qsTr("accept ... (via, at, after, when)"),
                    qsTr("assign x := value"), qsTr("terminate"), qsTr("if condition { ... }"),
                    qsTr("while condition { ... }"), qsTr("loop { ... } until condition"),
                    qsTr("for x in values { ... }")]
        }
        Label {
            visible: dialog.details.isActionUsage === true && formBox.currentIndex > 0 && formBox.currentIndex !== 7
            text: formBox.currentIndex === 5 || formBox.currentIndex === 6 ? qsTr("Condition") : qsTr("What")
            color: Theme.textSecondary
        }
        TextField {
            id: clauseField
            objectName: "actionClauseField"
            visible: dialog.details.isActionUsage === true && formBox.currentIndex > 0 && formBox.currentIndex !== 7
            Layout.fillWidth: true
            font.family: Theme.monoFamily
            placeholderText: ["", "new Show(picture) to screen", "scene : Scene via viewPort", "position := x_out",
                              qsTr("optional, e.g. processor"), "charge < 100", "n < 10", "", "power in powerProfile"]
                             [formBox.currentIndex]
            onAccepted: dialog.apply()
            Accessible.name: qsTr("What the action does")
        }
        Label {
            visible: dialog.details.isActionUsage === true && (formBox.currentIndex === 6 || formBox.currentIndex === 7)
            text: qsTr("Until")
            color: Theme.textSecondary
        }
        TextField {
            id: untilField
            objectName: "untilField"
            visible: dialog.details.isActionUsage === true && (formBox.currentIndex === 6 || formBox.currentIndex === 7)
            Layout.fillWidth: true
            font.family: Theme.monoFamily
            placeholderText: qsTr("optional, e.g. charge >= 100")
            onAccepted: dialog.apply()
            Accessible.name: qsTr("Until condition")
        }

        CheckBox {
            id: parallelCheck
            objectName: "parallelCheck"
            Layout.columnSpan: 2
            visible: dialog.details.isState === true
            text: qsTr("Parallel (its states are concurrent)")
        }

        // Expression of a constraint (condition) or calculation (result), written last in its body
        Label {
            visible: dialog.details.hasExpression === true
            Layout.alignment: Qt.AlignTop
            Layout.topMargin: 8
            text: dialog.details.isConstraint === true ? qsTr("Constraint") : qsTr("Result")
            color: Theme.textSecondary
        }
        ScrollView {
            visible: dialog.details.hasExpression === true
            Layout.fillWidth: true
            Layout.preferredHeight: 120

            TextArea {
                id: expressionArea
                font.family: Theme.monoFamily
                font.pixelSize: 13
                wrapMode: TextEdit.NoWrap
                selectByMouse: true
                placeholderText: dialog.details.isConstraint === true ? "x >= 0.0 and x <= 255" : "raw * 100.0 / 128.0 - 100.0"
                Accessible.name: qsTr("Expression")
            }
        }
        Label {
            visible: dialog.details.hasExpression === true
            Layout.columnSpan: 2
            Layout.fillWidth: true
            wrapMode: Text.Wrap
            font.pixelSize: 12
            color: Theme.textSecondary
            text: dialog.details.isConstraint === true
                  ? qsTr("Parameters (in x : Real) are added with the Attribute tool and edited by double-clicking them.")
                  : qsTr("Parameters and the result (return) are attributes: add them with the Attribute tool, set \"in\" or \"return\" as prefix.")
        }

        // text of a requirement / use case / verification (doc /* ... */)
        Label {
            visible: dialog.details.hasDoc === true
            Layout.alignment: Qt.AlignTop
            Layout.topMargin: 8
            text: qsTr("Text")
            color: Theme.textSecondary
        }
        ScrollView {
            visible: dialog.details.hasDoc === true
            Layout.fillWidth: true
            Layout.preferredHeight: 110

            TextArea {
                id: docArea
                objectName: "docArea"
                font.pixelSize: 13
                wrapMode: TextEdit.Wrap
                selectByMouse: true
                placeholderText: qsTr("The vehicle shall ...")
                Accessible.name: qsTr("Text (doc)")
            }
        }

        // a constraint in a requirement: require / assume / assert / plain
        Label {
            visible: dialog.details.isConstraintUsage === true && dialog.details.inRequirement === true
            text: qsTr("Kind")
            color: Theme.textSecondary
        }
        ComboBox {
            id: constraintRoleBox

            readonly property var roles: ["require constraint", "assume constraint", "assert constraint", "constraint"]

            objectName: "constraintRoleBox"
            visible: dialog.details.isConstraintUsage === true && dialog.details.inRequirement === true
            Layout.fillWidth: true
            model: [qsTr("require (the requirement demands it)"), qsTr("assume (it may be taken as given)"),
                    qsTr("assert"), qsTr("constraint")]
        }

        // entry / do / exit action of a state
        Label {
            visible: dialog.details.stateAction === true
            text: qsTr("Role")
            color: Theme.textSecondary
        }
        ComboBox {
            id: roleBox
            visible: dialog.details.stateAction === true
            Layout.fillWidth: true
            model: [qsTr("entry action"), qsTr("do action"), qsTr("exit action"), qsTr("action (no role)")]
        }

        CheckBox {
            id: assertCheck
            Layout.columnSpan: 2
            visible: dialog.details.isConstraintUsage === true && dialog.details.inRequirement !== true
            text: qsTr("Assert (the constraint must always hold)")
        }

        CheckBox {
            id: referenceCheck
            Layout.columnSpan: 2
            visible: dialog.details.isAction === true
            text: qsTr("Reference an existing action (perform name;)")
        }

        Dialog {
            id: impactDialog
            objectName: "editImpactDialog"

            property var values: ({})
            property var items: []
            property bool renames: false

            parent: Overlay.overlay
            anchors.centerIn: parent
            modal: true
            width: 540
            title: qsTr("This also changes other elements")
            standardButtons: Dialog.Ok | Dialog.Cancel
            onAccepted: {
                let values = Object.assign({}, impactDialog.values)
                values.renameReferences = impactDialog.renames && renameReferencesCheck.checked
                dialog.commit(values)
            }

            ColumnLayout {
                width: parent.width
                spacing: 8
                Label {
                    Layout.fillWidth: true
                    text: qsTr("Apply the change anyway?")
                    font.bold: true
                }
                ListView {
                    Layout.fillWidth: true
                    Layout.preferredHeight: Math.min(contentHeight, 300)
                    clip: true
                    model: impactDialog.items
                    spacing: 4
                    delegate: Label {
                        required property var modelData
                        width: ListView.view.width
                        text: "\u2022 " + modelData
                        wrapMode: Text.Wrap
                    }
                }
                CheckBox {
                    id: renameReferencesCheck
                    visible: impactDialog.renames
                    text: qsTr("Rename these references as well (else they name nothing)")
                }
            }
        }

        Label {
            id: errorLabel
            Layout.columnSpan: 2
            Layout.fillWidth: true
            visible: text.length > 0
            wrapMode: Text.Wrap
            color: Theme.danger
        }
    }
}
