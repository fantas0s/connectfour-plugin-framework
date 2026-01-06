#include "gamerunner.h"
#include "../interface/connectfourplugin.h"
#include "gametablemodel.h"

#include <QColor>

static constexpr int s_columns{7};
static constexpr int s_rows{6};

GameRunner::GameRunner(QObject *parent)
    : QObject{parent}
{
    for (int column = 0; column < s_columns; ++column) {
        m_gameTable.append(QVariantList(s_rows, QVariant::fromValue(QColor{Qt::GlobalColor::white})));
    }
    m_tableModel = std::make_unique<GameTableModel>(m_gameTable);
}

QStringList GameRunner::pluginPaths() const
{
    return m_pluginPaths;
}

void GameRunner::setPluginPaths(const QStringList &input)
{
    if (m_pluginPaths != input) {
        m_pluginPaths = input;
        emit pluginPathsChanged();
    }
}

QAbstractItemModel *GameRunner::tableModel() const
{
    return m_tableModel.get();
}

void GameRunner::start()
{
    m_leftPlugin.reset();
    m_rightPlugin.reset();
    if (m_pluginPaths.size() != 2) {
        qWarning() << "Not both plugin paths available!";
        return;
    }
    m_leftPlugin = std::make_unique<QPluginLoader>(m_pluginPaths.front());
    m_rightPlugin = std::make_unique<QPluginLoader>(m_pluginPaths.back());
    auto leftPlugin = qobject_cast<ConnectFourPluginInterface *>(m_leftPlugin->instance());
    auto rightPlugin = qobject_cast<ConnectFourPluginInterface *>(m_rightPlugin->instance());
    if (!leftPlugin || !rightPlugin) {
        qWarning() << "Failed to load plugins!";
        return;
    }
}
