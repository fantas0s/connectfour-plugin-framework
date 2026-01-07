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
    }
    ColumnLayout {
        anchors.fill: parent
        RowLayout {
            Layout.fillWidth: true
            Label {
                Layout.fillWidth: true
                text: _runner.leftPlayer
            }
            Label {
                Layout.fillWidth: true
                text: _runner.rightPlayer
            }
        }
        Label {
            Layout.fillWidth: true
            text: _runner.gameState
        }
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "blue"
            TableView {
                id: _tableView
                anchors.fill: parent
                model: _runner.tableModel
                columnSpacing: 4
                rowSpacing: 4
                delegate: TableDelegate {
                    implicitWidth: (_tableView.width / _tableView.columns) - 4
                    implicitHeight: (_tableView.height / _tableView.rows) - 4
                }
            }
        }
    }
}

