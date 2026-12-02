pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Two step wizard: name and summary. The digital twin references the current commit of the open online project,
// as defined by the TwinRequest of the server API.
AppDialog {
    id: wizard

    readonly property var document: AppController.currentDocument
    property int step: 0
    readonly property var stepTitles: [qsTr("Name"), qsTr("Summary")]
    readonly property int lastStep: stepTitles.length - 1
    readonly property bool canAdvance: nameField.text.trim().length > 0

    function openWizard() {
        step = 0
        nameField.text = ""
        open()
        nameField.forceActiveFocus()
    }

    title: qsTr("Create digital twin")
    width: 560
    height: 380

    ColumnLayout {
        anchors.fill: parent
        spacing: Theme.spacingL

        // ---------------------------------------------------------------- stepper
        RowLayout {
            Layout.fillWidth: true
            spacing: 0

            Repeater {
                model: wizard.stepTitles

                RowLayout {
                    id: stepItem

                    required property int index
                    required property string modelData
                    readonly property bool reached: wizard.step >= index

                    Layout.fillWidth: index < wizard.stepTitles.length - 1
                    spacing: Theme.spacingS

                    Rectangle {
                        implicitWidth: 26
                        implicitHeight: 26
                        radius: height / 2
                        color: stepItem.reached ? Theme.primary : "transparent"
                        border.width: 1
                        border.color: stepItem.reached ? Theme.primary : Theme.outline
                        Behavior on color { ColorAnimation { duration: Theme.durationShort3; easing.type: Easing.BezierSpline; easing.bezierCurve: Theme.easingStandard } }

                        Label {
                            anchors.centerIn: parent
                            text: stepItem.index + 1
                            font: Theme.typeLabelMedium
                            color: stepItem.reached ? Theme.textOnPrimary : Theme.textOnSurfaceVariant
                        }
                    }
                    Label {
                        text: stepItem.modelData
                        font: wizard.step === stepItem.index ? Theme.typeTitleSmall : Theme.typeBodyMedium
                        color: wizard.step === stepItem.index ? Theme.textOnSurface : Theme.textOnSurfaceVariant
                    }
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.leftMargin: Theme.spacingS
                        Layout.rightMargin: Theme.spacingM
                        Layout.preferredHeight: 1
                        visible: stepItem.index < wizard.stepTitles.length - 1
                        color: wizard.step > stepItem.index ? Theme.primary : Theme.outlineVariant
                    }
                }
            }
        }

        // ---------------------------------------------------------------- pages
        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: wizard.step

            ColumnLayout {
                spacing: Theme.spacingM

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    lineHeightMode: Text.FixedHeight
                    lineHeight: Theme.lineHeightBodyMedium
                    color: Theme.textOnSurfaceVariant
                    text: qsTr("Give the digital twin a name. It is created from the current commit of the open online project.")
                }
                TextField {
                    id: nameField
                    Layout.fillWidth: true
                    placeholderText: qsTr("Name of the digital twin")
                    selectByMouse: true
                    selectionColor: Theme.primary
                    selectedTextColor: Theme.textOnPrimary
                    onAccepted: if (wizard.canAdvance) wizard.step = 1
                }
                Item { Layout.fillHeight: true }
            }

            ColumnLayout {
                spacing: Theme.spacingM

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    lineHeightMode: Text.FixedHeight
                    lineHeight: Theme.lineHeightBodyMedium
                    color: Theme.textOnSurfaceVariant
                    text: qsTr("Check your input. The digital twin is created on the server when you continue.")
                }
                GridLayout {
                    Layout.fillWidth: true
                    columns: 2
                    columnSpacing: Theme.spacingL
                    rowSpacing: Theme.spacingS

                    Label { text: qsTr("Name"); color: Theme.textOnSurfaceVariant }
                    Label { Layout.fillWidth: true; text: nameField.text.trim(); font: Theme.typeTitleSmall; elide: Text.ElideRight }
                    Label { text: qsTr("Project"); color: Theme.textOnSurfaceVariant }
                    Label { Layout.fillWidth: true; text: wizard.document ? wizard.document.title : ""; elide: Text.ElideRight }
                    Label { text: qsTr("Commit"); color: Theme.textOnSurfaceVariant }
                    Label {
                        Layout.fillWidth: true
                        text: wizard.document ? wizard.document.commitId : ""
                        font: Theme.typeCode
                        elide: Text.ElideMiddle
                    }
                }
                Item { Layout.fillHeight: true }
            }
        }
    }

    footer: DialogFooter {
        spread: true

        TextButton {
            text: qsTr("Cancel")
            onClicked: wizard.reject()
        }
        Item { Layout.fillWidth: true }
        TextButton {
            text: qsTr("Back")
            visible: wizard.step > 0
            onClicked: wizard.step -= 1
        }
        TextButton {
            text: qsTr("Next")
            visible: wizard.step < wizard.lastStep
            enabled: wizard.canAdvance
            onClicked: wizard.step += 1
        }
        TextButton {
            text: qsTr("Create")
            visible: wizard.step === wizard.lastStep
            enabled: wizard.canAdvance && !AppController.busy
            onClicked: wizard.accept()
        }
    }

    onAccepted: AppController.createDigitalTwin(nameField.text.trim())
}
