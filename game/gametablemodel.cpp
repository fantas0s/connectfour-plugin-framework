#include "gametablemodel.h"

#include <QColor>

GameTableModel::GameTableModel(QList<QVariantList> initialState)
    : QAbstractTableModel{nullptr}
    , m_gameState{initialState}
{}

void GameTableModel::setGameState(QList<QVariantList> gameState)
{
    beginResetModel();
    m_gameState = gameState;
    endResetModel();
}

int GameTableModel::rowCount(const QModelIndex &parent) const
{
    if (!m_gameState.empty())
        return m_gameState.front().size();
    else
        return 0;
}

int GameTableModel::columnCount(const QModelIndex &parent) const
{
    return m_gameState.size();
}

QVariant GameTableModel::data(const QModelIndex &index, int role) const
{
    QVariant color = m_gameState.at(index.column()).at(index.row());
    switch (static_cast<Roles>(role)) {
    case Roles::Color:
        if (color.isValid())
            return color.value<QColor>();
        else
            return QColor{Qt::GlobalColor::transparent};
    case Roles::Valid:
        return color.isValid();
    default:
        return {};
    }
}

QHash<int, QByteArray> GameTableModel::roleNames() const
{
    static const QHash<int, QByteArray> roleTable{{static_cast<int>(Roles::Color), "color"},
                                                  {static_cast<int>(Roles::Valid), "isValid"}};
    return roleTable;
}
