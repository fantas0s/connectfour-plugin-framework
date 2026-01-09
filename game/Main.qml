import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Window {
    width: 640
    height: 640
    visible: true
    title: qsTr("Connect Four")

    PluginScanner {
        id: _scanner
    }

    Pane {
        id: _mainPane
        anchors.fill: parent
        ColumnLayout {
            anchors.fill: parent
            RowLayout {
                Layout.fillWidth: true
                Button {
                    text: qsTr("Load plugins")
                    onClicked: _scanner.loadPlugins()
                }
                Label {
                    Layout.fillWidth: true
                    horizontalAlignment: Label.AlignLeft
                    text: _scanner.loadingState
                }
            }
            RowLayout {
                Layout.fillWidth: true

                ComboBox {
                    Layout.fillWidth: true
                    Layout.maximumWidth: (_mainPane.width - 20) / 2
                    model: _scanner.nameList
                    onCurrentIndexChanged: _scanner.leftIndex = currentIndex
                }

                ComboBox {
                    Layout.fillWidth: true
                    Layout.maximumWidth: (_mainPane.width - 20) / 2
                    model: _scanner.nameList
                    onCurrentIndexChanged: _scanner.rightIndex = currentIndex
                }
            }
            Button {
                text: qsTr("Play!")
                enabled: _game.loaded && !_game.running
                onClicked: _game.start()
            }
            Game {
                id: _game
                Layout.fillHeight: true
                Layout.fillWidth: true
                pluginPaths: _scanner.pluginPaths
            }
        }
    }
}
