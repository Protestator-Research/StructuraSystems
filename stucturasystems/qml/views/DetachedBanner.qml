import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import StructuraSystems

// Banner above the editor while an older commit is shown instead of the head of the branch.
Pane {
    id: banner

    property bool shown: false
    property string commitId
    property string branchName
    property bool busy: false
    property date commitDate

    signal returnRequested()
    signal newBranchRequested()

    function _refreshDate() {
        commitDate = AppController.commitHistory.createdOf(commitId)
    }

    onCommitIdChanged: _refreshDate()
    Component.onCompleted: _refreshDate()

    Connections {
        target: AppController.commitHistory

        function onModelReset() {
            banner._refreshDate()
        }
    }

    /** Narrow banner (history panel open): the buttons get shorter texts, so that the message stays readable. */
    readonly property bool narrow: width < 760
    readonly property string dateText: Theme.formatCommitDate(commitDate)

    implicitHeight: shown ? 56 : 0
    visible: implicitHeight > 0
    clip: true
    padding: 0
    leftPadding: Theme.spacingL
    rightPadding: Theme.spacingM
    background: Rectangle {
        color: Theme.warningContainer

        Rectangle {
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            height: 1
            color: Theme.outlineVariant
        }
    }

    Behavior on implicitHeight {
        NumberAnimation { duration: Theme.durationShort4; easing.type: Easing.BezierSpline; easing.bezierCurve: Theme.easingStandard }
    }

    contentItem: RowLayout {
        spacing: Theme.spacingM

        Icon {
            color: Theme.textOnWarningContainer
            source: Theme.iconHistory
        }
        Label {
            Layout.fillWidth: true
            wrapMode: Text.Wrap
            lineHeightMode: Text.FixedHeight
            lineHeight: Theme.lineHeightBodyMedium
            maximumLineCount: 2
            elide: Text.ElideRight
            color: Theme.textOnWarningContainer
            text: banner.dateText.length > 0
                  ? qsTr("Viewing commit %1 from %2 — read-only").arg(banner.commitId.substring(0, 8)).arg(banner.dateText)
                  : qsTr("Viewing commit %1 — read-only").arg(banner.commitId.substring(0, 8))
        }
        TonalButton {
            text: banner.narrow ? qsTr("New branch") : qsTr("New branch from here")
            enabled: !banner.busy && AppController.currentDocumentReachable
            icon.source: Theme.iconBranch
            icon.width: Theme.iconSizeSmall
            icon.height: Theme.iconSizeSmall
            onClicked: banner.newBranchRequested()
        }
        FilledButton {
            text: banner.narrow ? qsTr("Back to head")
                                : banner.branchName.length > 0 ? qsTr("Back to %1 head").arg(banner.branchName) : qsTr("Back to branch head")
            enabled: !banner.busy
            icon.source: Theme.iconBack
            icon.width: Theme.iconSizeSmall
            icon.height: Theme.iconSizeSmall
            onClicked: banner.returnRequested()
        }
    }

}
