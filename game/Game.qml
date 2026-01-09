import QtQuick
import QtQuick.Layouts
import QtQuick.Controls

Item {
    id: _root
    required property list<string> pluginPaths
    readonly property bool loaded: pluginPaths.length === 2
    property alias running: _runner.gameRunning
    function start() {
        _runner.start()
    }
    GameRunner {
        id: _runner
        pluginPaths: _root.pluginPaths
        onInvalidMoveChanged: {
            if (_runner.invalidMove)
                _invalidMoveDialog.open()
        }
    }
    ColumnLayout {
        anchors.fill: parent
        spacing: 12
        RowLayout {
            id: _playerRow
            Layout.fillWidth: true
            spacing: 20
            Label {
                Layout.alignment: Qt.AlignTop
                Layout.fillWidth: true
                Layout.maximumWidth: (_root.width - _playerRow.spacing) / 2
                text: qsTr("<b>Left Player:</b><br/>%1").arg(_runner.leftPlayer)
                wrapMode: Text.WordWrap
            }
            Label {
                Layout.alignment: Qt.AlignTop
                Layout.fillWidth: true
                Layout.maximumWidth: (_root.width - _playerRow.spacing) / 2
                text: qsTr("<b>Right Player:</b><br/>%1").arg(_runner.rightPlayer)
                wrapMode: Text.WordWrap
            }
        }
        Label {
            Layout.fillWidth: true
            text: _runner.gameState
            horizontalAlignment: Text.AlignHCenter
            font.pixelSize: _runner.gameRunning ? 20 : 16
            font.bold: _root.loaded && !_runner.gameRunning
        }
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "blue"
            TableView {
                id: _tableView
                anchors.fill: parent
                anchors.margins: 4
                model: _runner.tableModel
                columnSpacing: 4
                rowSpacing: 4
                delegate: TableDelegate {
                    userMoveAllowed: _runner.userInputEnabled
                    implicitWidth: (_tableView.width / _tableView.columns) - 4
                    implicitHeight: (_tableView.height / _tableView.rows) - 4
                    onClicked: {
                        _runner.userClick(column)
                    }
                }
            }
            Dialog {
                id: _invalidMoveDialog
                anchors.centerIn: parent
                title: qsTr("Invalid move!")
                standardButtons: Dialog.Ok
                onClosed: _runner.invalidMove = false
            }
        }
    }
}

