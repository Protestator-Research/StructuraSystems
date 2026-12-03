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
                color: Theme.primary
            }

            contentItem: RowLayout {
                spacing: 4
                Icon {
                    size: Theme.iconSizeSmall
                    source: Theme.iconDiagram
                    color: tab.current ? Theme.primary : Theme.textOnSurfaceVariant
                }
                Label {
                    Layout.fillWidth: true
                    text: tab.modelData.title
                    elide: Text.ElideRight
                    font.weight: tab.current ? Font.DemiBold : Font.Normal
                    color: tab.current ? Theme.primary : Theme.textOnSurfaceVariant
                }
                IconToolButton {
                    iconSource: Theme.iconOpenWindow
                    iconSize: Theme.iconSizeSmall
                    containerSize: 28
                    implicitWidth: 32
                    implicitHeight: 32
                    tip: qsTr("Open in own window")
                    onClicked: bar.host.detach(tab.index)
                }
                IconToolButton {
                    iconSource: Theme.iconClose
                    iconSize: Theme.iconSizeSmall
                    containerSize: 28
                    implicitWidth: 32
                    implicitHeight: 32
                    tip: qsTr("Close the diagram editor")
                    onClicked: bar.host.close(tab.index)
                }
            }
        }
    }
}
