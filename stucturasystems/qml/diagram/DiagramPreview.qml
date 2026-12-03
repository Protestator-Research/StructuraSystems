import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import StructuraSystems

// Read-only diagram of one SysMLv2/KerML block, shown inside its element card (collapsed by default).
// With an imageFile (next to the document) the picture is kept as PNG: opened again with an unchanged text, the PNG is
// shown and the text is not imported again. Changed text (also by the diagram editor, with its node positions) makes
// the picture again. The enlarged view shows the diagram big (read only), from there the diagram editor is opened.
Item {
    id: preview

    property string source
    property string language: "SysMLv2"
    /** Path of the PNG of this diagram (next to the document); empty = none is kept (online documents). */
    property string imageFile: ""

    /** "Open in diagram editor" was clicked. */
    signal openRequested

    // the colours the picture was made with (another theme: made again)
    readonly property string look: String(Theme.surface) + String(Theme.textPrimary)
    // the stored picture is up to date: shown instead of the diagram
    property bool pictureShown: false
    // the picture was looked at: a new version is read from the file (an Image keeps its source otherwise)
    property int pictureRevision: 0

    function checkPicture() {
        pictureShown = imageFile.length > 0 && previewModel.imageCurrent(look)
        if (pictureShown)
            pictureRevision++
    }

    implicitHeight: 340

    onSourceChanged: checkPicture()
    onLanguageChanged: checkPicture()
    onImageFileChanged: checkPicture()
    onLookChanged: checkPicture()
    Component.onCompleted: checkPicture()

    DiagramPreviewModel {
        id: previewModel
        source: preview.source
        language: preview.language
        imageFile: preview.imageFile
        // the text is imported only when the diagram itself is shown (no stored picture, or the enlarged view)
        live: !preview.pictureShown || enlarged.opened
        onUpdated: {
            fitTimer.restart()
            if (!preview.pictureShown)
                pictureTimer.restart()
        }
    }

    // The layout is repeated once the real node sizes are known: fit again afterwards.
    Timer {
        id: fitTimer
        interval: 60
        onTriggered: {
            canvas.fitToContent()
            if (enlarged.opened)
                enlargedCanvas.fitToContent()
        }
    }
    // The picture is taken once the diagram is laid out and fitted.
    Timer {
        id: pictureTimer
        interval: 400
        onTriggered: {
            if (preview.imageFile.length === 0 || preview.pictureShown || !canvasFrame.visible
                    || canvasFrame.width < 10 || canvasFrame.height < 10)
                return
            const look = preview.look
            canvasFrame.grabToImage(result => {
                if (look === preview.look)
                    previewModel.saveImage(result.image, look)
            }, Qt.size(canvasFrame.width * 2, canvasFrame.height * 2))
        }
    }
    Connections {
        target: previewModel.controller.nodes
        function onGeometryChanged() {
            fitTimer.restart()
            if (!preview.pictureShown)
                pictureTimer.restart()
        }
    }
    onWidthChanged: fitTimer.restart()

    // What the shown picture or diagram leaves out (stored with the picture).
    readonly property var info: pictureShown && pictureRevision >= 0 ? previewModel.imageInfo()
                                : { elementCount: previewModel.elementCount, hiddenCount: previewModel.hiddenCount,
                                    hiddenSummary: previewModel.hiddenSummary, hiddenDetails: previewModel.hiddenDetails }

    ColumnLayout {
        anchors.fill: parent
        spacing: 6

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Label {
                Layout.fillWidth: true
                elide: Text.ElideRight
                font.pixelSize: 12
                color: Theme.textSecondary
                text: preview.info.elementCount === 0
                      ? qsTr("Nothing in this block can be shown as a diagram (yet).")
                      : preview.info.hiddenCount > 0
                        ? qsTr("Not shown: %1").arg(preview.info.hiddenSummary)
                        : qsTr("Everything in this block is shown.")

                HoverHandler {
                    id: summaryHover
                }
                ToolTip.visible: summaryHover.hovered && preview.info.hiddenCount > 0
                ToolTip.text: preview.info.hiddenDetails
                ToolTip.delay: 500
            }
            Button {
                flat: true
                text: qsTr("Enlarge")
                icon.source: Theme.iconPreview
                icon.color: "transparent"
                icon.width: 18
                icon.height: 18
                onClicked: enlarged.open()
                ToolTip.visible: hovered
                ToolTip.text: qsTr("Show the diagram big (read only)")
                ToolTip.delay: 600
            }
            Button {
                flat: true
                text: qsTr("Open in diagram editor")
                icon.source: Theme.iconDiagram
                icon.color: "transparent"
                icon.width: 18
                icon.height: 18
                onClicked: preview.openRequested()
            }
        }

        Rectangle {
            id: canvasFrame

            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 8
            color: Theme.surface
            border.width: 1
            border.color: Theme.outline
            clip: true

            // the stored picture (unchanged text)
            Image {
                anchors.fill: parent
                anchors.margins: 1
                visible: preview.pictureShown
                source: preview.pictureShown ? previewModel.imageUrl() + "#" + preview.pictureRevision : ""
                cache: false
                asynchronous: true
                fillMode: Image.PreserveAspectFit
                smooth: true
                mipmap: true
            }

            DiagramCanvas {
                id: canvas
                anchors.fill: parent
                anchors.margins: 1
                visible: !preview.pictureShown
                readOnly: true
                controller: previewModel.controller
            }

            // a click on the picture or the diagram shows it big
            TapHandler {
                onDoubleTapped: enlarged.open()
            }
        }
    }

    // ---------------------------------------------------------------- enlarged view (read only)
    Popup {
        id: enlarged
        objectName: "enlargedDiagram"

        parent: Overlay.overlay
        anchors.centerIn: parent
        width: parent ? parent.width * 0.9 : 800
        height: parent ? parent.height * 0.9 : 600
        modal: true
        padding: 12
        onOpened: fitTimer.restart()

        background: Rectangle {
            radius: 12
            color: Theme.surface
            border.width: 1
            border.color: Theme.outline
        }

        ColumnLayout {
            anchors.fill: parent
            spacing: 8

            RowLayout {
                Layout.fillWidth: true
                spacing: 8

                Label {
                    Layout.fillWidth: true
                    text: qsTr("Diagram (read only)")
                    font.pixelSize: 15
                    font.weight: Font.DemiBold
                    color: Theme.textPrimary
                }
                Button {
                    flat: true
                    text: qsTr("Fit")
                    onClicked: enlargedCanvas.fitToContent()
                }
                Button {
                    text: qsTr("Edit in diagram editor")
                    highlighted: true
                    icon.source: Theme.iconDiagram
                    icon.color: "transparent"
                    icon.width: 18
                    icon.height: 18
                    onClicked: {
                        enlarged.close()
                        preview.openRequested()
                    }
                }
                Button {
                    flat: true
                    text: "✕"
                    onClicked: enlarged.close()
                    ToolTip.visible: hovered
                    ToolTip.text: qsTr("Close (Esc)")
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: 8
                color: "transparent"
                border.width: 1
                border.color: Theme.outline
                clip: true

                DiagramCanvas {
                    id: enlargedCanvas
                    anchors.fill: parent
                    anchors.margins: 1
                    readOnly: true
                    controller: previewModel.controller
                }
            }
        }
    }
}
