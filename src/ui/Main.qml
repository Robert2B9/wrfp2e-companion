import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Companion

// View: draws what the controller says, and nothing more.
ApplicationWindow {
    id: root

    required property AppController controller

    width: 900
    height: 600
    visible: true
    title: root.controller.title

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 8

        Label {
            Layout.alignment: Qt.AlignHCenter
            text: root.controller.title
            font.pixelSize: 28
        }
        Label {
            Layout.alignment: Qt.AlignHCenter
            text: qsTr("Version %1. Nothing to do here yet.").arg(root.controller.version)
        }
    }
}
