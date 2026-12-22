import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Application name, version, organisation, license and icon credit.
AppDialog {
    id: dialog

    component LinkLabel: Label {
        Layout.fillWidth: true
        wrapMode: Text.Wrap
        lineHeightMode: Text.FixedHeight
        lineHeight: Theme.lineHeightBodyMedium
        textFormat: Text.StyledText
        linkColor: Theme.primary
        color: Theme.textOnSurface
        onLinkActivated: link => Qt.openUrlExternally(link)

        HoverHandler {
            cursorShape: parent.hoveredLink.length > 0 ? Qt.PointingHandCursor : Qt.ArrowCursor
        }
    }

    title: qsTr("About")
    width: 460

    ColumnLayout {
        anchors.fill: parent
        spacing: Theme.spacingL

        RowLayout {
            Layout.fillWidth: true
            spacing: Theme.spacingL

            Rectangle {
                implicitWidth: 64
                implicitHeight: 64
                radius: Theme.shapeLarge
                color: Theme.secondaryContainer

                Icon {
                    anchors.centerIn: parent
                    size: Theme.iconSizeLarge
                    color: Theme.textOnSecondaryContainer
                    source: Theme.iconTwin
                }
            }
            ColumnLayout {
                spacing: 2

                Label {
                    text: Qt.application.name
                    font: Theme.typeTitleLarge
                    color: Theme.textOnSurface
                }
                Label {
                    text: qsTr("Version %1").arg(Qt.application.version)
                    color: Theme.textOnSurfaceVariant
                }
            }
        }

        Label {
            Layout.fillWidth: true
            wrapMode: Text.Wrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodyMedium
            color: Theme.textOnSurfaceVariant
            text: AppController.digitalTwinsEnabled
                  ? qsTr("A test platform for the SysML v2 library and for developing digital twins.")
                  : qsTr("A test platform for the SysML v2 library.")
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 1
            color: Theme.outlineVariant
        }

        GridLayout {
            Layout.fillWidth: true
            columns: 2
            columnSpacing: Theme.spacingL
            rowSpacing: Theme.spacingS

            Label {
                Layout.alignment: Qt.AlignTop
                text: qsTr("Developed by")
                color: Theme.textOnSurfaceVariant
            }
            LinkLabel {
                text: qsTr("Protestator-Research<br>"
                           + "<a href=\"mailto:info@protestator-research.com\">info@protestator-research.com</a><br>"
                           + "<a href=\"https://protestator-research.com/\">https://protestator-research.com/</a>")
            }

            Label {
                Layout.alignment: Qt.AlignTop
                text: qsTr("License")
                color: Theme.textOnSurfaceVariant
            }
            LinkLabel {
                text: qsTr("GNU General Public License v3 "
                           + "(<a href=\"https://www.gnu.org/licenses/gpl-3.0.html\">gnu.org/licenses/gpl-3.0</a>)")
            }

            Label {
                Layout.alignment: Qt.AlignTop
                text: qsTr("Icons")
                color: Theme.textOnSurfaceVariant
            }
            LinkLabel {
                text: qsTr("<a href=\"https://fonts.google.com/icons\">Material Symbols</a> by Google, "
                           + "Apache License 2.0")
            }

            Label {
                Layout.alignment: Qt.AlignTop
                text: qsTr("Fonts")
                color: Theme.textOnSurfaceVariant
            }
            LinkLabel {
                text: qsTr("<a href=\"https://fonts.google.com/specimen/Roboto\">Roboto</a>, "
                           + "<a href=\"https://fonts.google.com/specimen/Roboto+Mono\">Roboto Mono</a>, "
                           + "SIL Open Font License 1.1")
            }
        }
    }

    footer: DialogFooter {
        TextButton {
            text: qsTr("Close")
            onClicked: dialog.close()
        }
    }
}
