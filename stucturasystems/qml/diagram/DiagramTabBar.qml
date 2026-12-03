pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import StructuraSystems

// The tabs of the diagram editors (DiagramTabHost) in the top bar of the main window, after the tabs of the documents:
// a click shows the editor beside its document, the buttons open it in an own window or close it.
RowLayout {
    id: bar

    property DiagramTabHost host

    spacing: 0
    visible: host !== null && host.views.length > 0

    Repeater {
        model: bar.host ? bar.host.views : []

        TabButton {
            id: tab

            required property int index
            required property var modelData

            readonly property bool current: bar.host.current === tab.index

            Layout.fillHeight: true
            implicitWidth: Math.min(Math.max(contentItem.implicitWidth + leftPadding + rightPadding, 140), 280)
            checkable: false
            checked: current
            padding: 6
            leftPadding: 12
            onClicked: bar.host.show(tab.index)

            Rectangle {
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                height: 2
                visible: tab.current
                color: Theme.accent
            }

            contentItem: RowLayout {
                spacing: 4
                Image {
                    Layout.preferredWidth: 16
                    Layout.preferredHeight: 16
                    source: Theme.iconDiagram
                    sourceSize: Qt.size(16, 16)
                }
                Label {
                    Layout.fillWidth: true
                    text: tab.modelData.title
                    elide: Text.ElideRight
                    font.weight: tab.current ? Font.DemiBold : Font.Normal
                    color: tab.current ? Theme.textPrimary : Theme.textSecondary
                }
                ToolButton {
                    implicitWidth: 28
                    implicitHeight: 28
                    padding: 0
                    text: "↗"
                    font.pixelSize: 14
                    onClicked: bar.host.detach(tab.index)
                    ToolTip.visible: hovered
                    ToolTip.text: qsTr("Open in own window")
                    ToolTip.delay: 600
                }
                IconToolButton {
                    iconSource: Theme.iconClose
                    iconSize: 16
                    implicitWidth: 28
                    implicitHeight: 28
                    padding: 0
                    tip: qsTr("Close the diagram editor")
                    onClicked: bar.host.close(tab.index)
                }
            }
        }
    }
}
