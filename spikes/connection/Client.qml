import QtQuick
import QtQuick.Window

Window {
    width: 640
    height: 320
    visible: true
    title: "Connection test"

    Column {
        anchors.centerIn: parent
        spacing: 16

        Text { text: "The host's address. Press Enter to connect:"; font.pixelSize: 18 }
        Rectangle {
            width: 320; height: 36; border.width: 1
            TextInput {
                anchors.fill: parent
                anchors.margins: 8
                text: firstHost
                font.pixelSize: 18
                focus: true
                onAccepted: connection.open(text)
            }
        }
        Text { text: connection.status; font.pixelSize: 18 }
    }
}
