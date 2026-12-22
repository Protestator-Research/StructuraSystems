import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Asks whether the certificate of a server is trusted that is not valid by the normal verification (self-signed, unknown issuer,
// expired, wrong name, or one that changed since the user accepted it). Nothing is sent to the server before the answer.
//
// Exactly one of trusted(fingerprint) and declined(fingerprint) is emitted for every request: trusted() when "Trust certificate" is
// pressed, declined() for every other way the user closes the dialog (Cancel, Escape). The answer is given when the user decides, not
// after the closing animation, and carries the fingerprint that was shown. withdraw() closes the dialog without any answer.
// A new openFor() always ends in an open dialog, also while the previous one is still closing.
//
// All texts of the certificate come from the server and are untrusted: they are shown as plain text, wrapped and bounded in height, so
// the buttons stay visible in a small window.
AppDialog {
    id: dialog

    /** server, reason, changed, subject, issuer, validFrom, validTo, names, fingerprint, previousFingerprint (see AppController::certificateRequested). */
    property var details: ({})
    readonly property bool changed: details.changed === true
    readonly property var names: details.names !== undefined ? details.names : []

    signal trusted(string fingerprint)
    signal declined(string fingerprint)

    function openFor(info) {
        details = info
        // A request that is still waiting for its answer only gets the new data (the answer carries what is shown).
        const started = answer.begin(info.fingerprint !== undefined ? info.fingerprint : "")
        // Also while the previous dialog is closing (visible stays true during the animation): open() brings it back.
        if (started || !opened)
            open()
    }

    // The remote changed: the request is gone, no answer.
    function withdraw() {
        answer.withdraw()
        close()
    }

    AnswerOnce {
        id: answer

        onTrusted: fingerprint => dialog.trusted(fingerprint)
        onDeclined: fingerprint => dialog.declined(fingerprint)
    }

    title: changed ? qsTr("Certificate has changed") : qsTr("Untrusted certificate")
    closePolicy: Popup.CloseOnEscape
    width: Math.min(560, parent.width - 2 * Theme.spacingL)
    // Never taller than the window: the content scrolls, the buttons stay.
    height: Math.min(implicitHeight, parent.height - 2 * Theme.spacingL)
    onOpened: cancelButton.forceActiveFocus()
    onAccepted: answer.accept()
    // Escape and every close that was not an answer (Cancel calls reject()) decline when the closing starts.
    onAboutToHide: answer.decline()

    footer: DialogFooter {
        TextButton {
            id: cancelButton
            text: qsTr("Cancel")
            Accessible.name: qsTr("Cancel, do not trust the certificate")
            onClicked: dialog.reject()
        }
        TextButton {
            text: qsTr("Trust certificate")
            destructive: true
            Accessible.name: qsTr("Trust this certificate")
            onClicked: dialog.accept()
        }
    }

    // One captioned value: wrapped (also inside a long word), at most a few lines.
    component CertificateField: ColumnLayout {
        id: field

        property string caption
        property string value
        property int maxLines: 3

        Layout.fillWidth: true
        spacing: 0
        visible: value.length > 0

        Label {
            Layout.fillWidth: true
            text: field.caption
            textFormat: Text.PlainText
            font: Theme.typeLabelMedium
            color: Theme.textOnSurfaceVariant
        }
        Label {
            Layout.fillWidth: true
            text: field.value
            textFormat: Text.PlainText
            wrapMode: Text.WrapAnywhere
            maximumLineCount: field.maxLines
            elide: Text.ElideRight
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodyMedium
            Accessible.name: field.caption + ": " + field.value
        }
    }

    // A fingerprint the user can select and copy.
    component FingerprintField: ColumnLayout {
        id: fingerprintField

        property string caption
        property string value
        property bool copyable: true

        Layout.fillWidth: true
        spacing: 0
        visible: value.length > 0

        Label {
            Layout.fillWidth: true
            text: fingerprintField.caption
            textFormat: Text.PlainText
            font: Theme.typeLabelMedium
            color: Theme.textOnSurfaceVariant
        }
        RowLayout {
            Layout.fillWidth: true
            spacing: Theme.spacingS

            TextEdit {
                id: fingerprintText
                Layout.fillWidth: true
                text: fingerprintField.value
                textFormat: TextEdit.PlainText
                readOnly: true
                selectByMouse: true
                selectionColor: Theme.primary
                selectedTextColor: Theme.textOnPrimary
                wrapMode: TextEdit.WrapAnywhere
                font: Theme.typeCodeSmall
                color: Theme.textOnSurface
                Accessible.role: Accessible.StaticText
                Accessible.name: fingerprintField.caption + ": " + fingerprintField.value
            }
            TextButton {
                visible: fingerprintField.copyable
                text: qsTr("Copy")
                Accessible.name: qsTr("Copy the fingerprint")
                onClicked: {
                    fingerprintText.selectAll()
                    fingerprintText.copy()
                    fingerprintText.deselect()
                }
            }
        }
    }

    contentItem: Flickable {
        id: flick

        implicitWidth: 480
        implicitHeight: body.implicitHeight
        contentWidth: width
        contentHeight: body.implicitHeight
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        ScrollBar.vertical: ScrollBar {}

        ColumnLayout {
            id: body

            // Room for the scroll bar on the right.
            width: flick.width - Theme.spacingM
            spacing: Theme.spacingM

            // The certificate changed: this is the case that needs the most attention.
            Rectangle {
                Layout.fillWidth: true
                visible: dialog.changed
                implicitHeight: warning.implicitHeight + 2 * Theme.spacingM
                radius: Theme.spacingS
                color: Theme.errorContainer

                Label {
                    id: warning
                    anchors.fill: parent
                    anchors.margins: Theme.spacingM
                    text: qsTr("The certificate of this server has changed since you accepted it. This can be a legitimate renewal, but it can also mean that someone intercepts the connection. Only continue if you expect this change.")
                    textFormat: Text.PlainText
                    wrapMode: Text.Wrap
                    lineHeightMode: Text.FixedHeight
                    lineHeight: Theme.lineHeightBodyMedium
                    color: Theme.textOnErrorContainer
                    Accessible.role: Accessible.AlertMessage
                }
            }
            Label {
                Layout.fillWidth: true
                visible: !dialog.changed
                text: qsTr("The server presented a certificate that is not trusted by this computer.")
                textFormat: Text.PlainText
                wrapMode: Text.Wrap
                lineHeightMode: Text.FixedHeight
                lineHeight: Theme.lineHeightBodyMedium
            }
            Label {
                Layout.fillWidth: true
                text: qsTr("Nothing has been sent to the server yet, neither your user name nor your password. Only trust the certificate if you know it.")
                textFormat: Text.PlainText
                wrapMode: Text.Wrap
                lineHeightMode: Text.FixedHeight
                lineHeight: Theme.lineHeightBodyMedium
                color: Theme.textOnSurfaceVariant
            }

            CertificateField { caption: qsTr("Server"); value: dialog.details.server !== undefined ? dialog.details.server : "" }
            CertificateField { caption: qsTr("Reason"); value: dialog.details.reason !== undefined ? dialog.details.reason : "" }
            CertificateField { caption: qsTr("Subject"); value: dialog.details.subject !== undefined ? dialog.details.subject : "" }
            CertificateField { caption: qsTr("Issuer"); value: dialog.details.issuer !== undefined ? dialog.details.issuer : "" }
            CertificateField {
                caption: qsTr("Valid from"); value: dialog.details.validFrom !== undefined ? dialog.details.validFrom : ""; maxLines: 2
            }
            CertificateField {
                caption: qsTr("Valid until"); value: dialog.details.validTo !== undefined ? dialog.details.validTo : ""; maxLines: 2
            }

            // The alternative names: a box that scrolls instead of growing.
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 0
                visible: dialog.names.length > 0

                Label {
                    Layout.fillWidth: true
                    text: qsTr("Alternative names")
                    textFormat: Text.PlainText
                    font: Theme.typeLabelMedium
                    color: Theme.textOnSurfaceVariant
                }
                ScrollView {
                    id: namesScroll

                    Layout.fillWidth: true
                    Layout.preferredHeight: Math.min(namesLabel.implicitHeight, 72)
                    contentWidth: availableWidth
                    clip: true

                    Label {
                        id: namesLabel
                        width: namesScroll.availableWidth
                        text: dialog.names.join("\n")
                        textFormat: Text.PlainText
                        wrapMode: Text.WrapAnywhere
                        lineHeightMode: Text.FixedHeight
                        lineHeight: Theme.lineHeightBodyMedium
                        Accessible.name: qsTr("Alternative names") + ": " + dialog.names.join(", ")
                    }
                }
            }

            FingerprintField {
                caption: dialog.changed ? qsTr("New SHA-256 fingerprint") : qsTr("SHA-256 fingerprint")
                value: dialog.details.fingerprint !== undefined ? dialog.details.fingerprint : ""
            }
            FingerprintField {
                visible: dialog.changed && value.length > 0
                caption: qsTr("Accepted SHA-256 fingerprint (before)")
                value: dialog.details.previousFingerprint !== undefined ? dialog.details.previousFingerprint : ""
                copyable: false
            }
        }
    }
}
