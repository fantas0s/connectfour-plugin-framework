import QtQuick

Item {
    id: _delegateRoot
    readonly property int size: Math.min(width, height)
    Rectangle {
        anchors.centerIn: parent
        width: _delegateRoot.size
        height: _delegateRoot.size
        radius: _delegateRoot.size / 2
        color: model.isValid ? model.color : "transparent"
        border.width: 1
        border.color: "black"
    }
}
