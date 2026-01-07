#include "gamerunner.h"
#include "../interface/connectfourplugin.h"
#include "gametablemodel.h"

#include <QColor>

static constexpr int s_columns{7};
static constexpr int s_rows{6};

const QVariant GameRunner::m_leftColor{QColor{Qt::GlobalColor::red}};
const QVariant GameRunner::m_rightColor{QColor{Qt::GlobalColor::white}};

GameRunner::GameRunner(QObject *parent)
    : QObject{parent}
{
    for (int column = 0; column < s_columns; ++column) {
        m_gameTable.append(QVariantList(s_rows, QVariant{}));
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
    // make this a thing we do repeatedly
    m_runningPlugin.reset();
    if (m_pluginPaths.size() != 2) {
        qWarning() << "Not both plugin paths available!";
        return;
    }
    m_runningPlugin = std::make_unique<PluginHandler>(this,
                                                      m_pluginPaths.at(m_leftTurn ? 0 : 1),
                                                      m_gameTable,
                                                      m_leftTurn ? m_leftColor : m_rightColor);
    connect(m_runningPlugin.get(),
            &PluginHandler::finished,
            this,
            &GameRunner::pluginHandlerFinished);
}

void GameRunner::pluginHandlerFinished(int column)
{
    // now should be check for win and next move if no win yet
    m_runningPlugin.reset();
}
