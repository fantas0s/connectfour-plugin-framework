#ifndef GAMERUNNER_H
#define GAMERUNNER_H
#include "gametablemodel.h"
#include "pluginhandler.h"
#include "plugininfo.h"

#include <QAbstractItemModel>
#include <QObject>
#include <QPluginLoader>
#include <QQmlEngine>

class GameRunner : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QStringList pluginPaths READ pluginPaths WRITE setPluginPaths NOTIFY
                   pluginPathsChanged FINAL)
    Q_PROPERTY(bool invalidMove READ invalidMove WRITE setInvalidMove NOTIFY invalidMoveChanged FINAL)
    Q_PROPERTY(QAbstractItemModel *tableModel READ tableModel CONSTANT FINAL)
    Q_PROPERTY(bool gameRunning READ gameRunning NOTIFY gameRunningChanged FINAL)
    Q_PROPERTY(QString gameState READ gameState NOTIFY gameStateChanged FINAL)
    Q_PROPERTY(QString leftPlayer READ leftPlayer NOTIFY playersChanged FINAL)
    Q_PROPERTY(QString rightPlayer READ rightPlayer NOTIFY playersChanged FINAL)
    Q_PROPERTY(bool userInputEnabled READ userInputEnabled NOTIFY userInputEnabledChanged FINAL)
public:
    explicit GameRunner(QObject *parent = nullptr);
    QStringList pluginPaths() const;
    void setPluginPaths(const QStringList &input);
    bool invalidMove() const;
    void setInvalidMove(bool value);
    QAbstractItemModel *tableModel() const;
    bool gameRunning() const;
    QString gameState() const;
    QString leftPlayer() const;
    QString rightPlayer() const;
    bool userInputEnabled() const;
    Q_INVOKABLE void start();
    Q_INVOKABLE void userClick(int column);

signals:
    void pluginPathsChanged();
    void invalidMoveChanged();
    void gameRunningChanged();
    void gameStateChanged();
    void playersChanged();
    void userInputEnabledChanged();

private slots:
    void pluginHandlerFinished(int column);

private:
    void clearTable();
    QString activePlayer() const;
    QString waitingPlayer() const;
    void doNextMove();
    bool applyMove(int column);
    bool gameGridFull() const;
    QVariant gameWinner() const;
    static QVariant fourSameConnected(const QVariantList &list);
    std::unique_ptr<GameTableModel> m_tableModel;
    QList<PluginInfo> m_pluginInfos;
    std::unique_ptr<PluginHandler> m_runningPlugin;
    QList<QVariantList> m_gameTable;
    QString m_gameState;
    bool m_invalidMove{false};
    bool m_leftTurn{true};
    bool m_gameRunning{false};
    bool m_userInputEnabled{false};
    static const QVariant m_leftColor;
    static const QVariant m_rightColor;
};

#endif // GAMERUNNER_H
