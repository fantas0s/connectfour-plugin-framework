import QtQuick

Item {
    Rectangle {
        anchors.fill: parent
        radius: Math.min(width, height)
        color: model.color
        visible: model.isValid
    }
}
