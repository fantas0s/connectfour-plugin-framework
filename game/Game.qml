import QtQuick

Rectangle {
    id: _root
    required property list<string> pluginPaths
    readonly property bool loaded: pluginPaths.length === 2
    function start() {
        _runner.start()
    }
    color: "blue"
    GameRunner {
        id: _runner
        pluginPaths: _root.pluginPaths
    }
    TableView {
        id: _tableView
        anchors.fill: parent
        model: _runner.tableModel
        delegate: TableDelegate {
            implicitWidth: _tableView.width / _tableView.columns
            implicitHeight: _tableView.height / _tableView.rows
        }
    }
}
