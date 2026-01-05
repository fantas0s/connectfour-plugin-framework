#ifndef GAMETABLEMODEL_H
#define GAMETABLEMODEL_H

#include <QAbstractTableModel>
#include <QQmlEngine>

class GameTableModel : public QAbstractTableModel
{
    Q_OBJECT
    QML_ELEMENT
public:
    enum class Roles { Color = Qt::ItemDataRole::UserRole, Valid };
    GameTableModel(QList<QVariantList> initialState);
    void setGameState(QList<QVariantList> gameState);
    Q_INVOKABLE int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    Q_INVOKABLE int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    Q_INVOKABLE QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

private:
    QList<QVariantList> m_gameState;
};

#endif // GAMETABLEMODEL_H
