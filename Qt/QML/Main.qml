import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: window

    visible: true
    width: 400
    height: 300
    title: "Qt QML Application"
    color: "#202124"

    property int counter: 0

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 15

        Text {
            text: "Counter Application"
            color: "white"
            font.pixelSize: 20
            Layout.alignment: Qt.AlignHCenter
        }

        Text {
            text: window.counter
            color: "white"
            font.pixelSize: 40
            Layout.alignment: Qt.AlignHCenter
        }

        Button {
            text: "Incrementa"
            Layout.fillWidth: true

            onClicked: {
                window.counter++
            }
        }

        Button {
            text: "Reset"
            Layout.fillWidth: true

            onClicked: {
                window.counter = 0
            }
        }
    }
}