import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Friendly placeholder with an icon, a headline, an explanation and optional action buttons.
Item {
    id: control

    property url iconSource
    property int iconSize: Theme.iconSizeLarge
    property string title
    property string text
    default property alias actions: actionRow.data

    implicitWidth: column.implicitWidth
    implicitHeight: column.implicitHeight

    ColumnLayout {
        id: column
        anchors.centerIn: parent
        width: Math.min(parent.width - 32, 360)
        spacing: Theme.spacingM

        Icon {
            Layout.alignment: Qt.AlignHCenter
            source: control.iconSource
            size: control.iconSize
            visible: control.iconSource.toString().length > 0
        }
        Label {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightTitleMedium
            text: control.title
            font: Theme.typeTitleMedium
            color: Theme.textOnSurface
        }
        Label {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodyMedium
            text: control.text
            visible: text.length > 0
            color: Theme.textOnSurfaceVariant
        }
        Flow {
            id: actionRow
            Layout.alignment: Qt.AlignHCenter
            Layout.topMargin: Theme.spacingS
            Layout.maximumWidth: column.width
            spacing: Theme.spacingS
        }
    }
}
