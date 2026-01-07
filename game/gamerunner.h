#ifndef GAMERUNNER_H
#define GAMERUNNER_H
#include "gametablemodel.h"
#include "pluginhandler.h"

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
    Q_PROPERTY(QAbstractItemModel *tableModel READ tableModel CONSTANT FINAL)
public:
    explicit GameRunner(QObject *parent = nullptr);
    QStringList pluginPaths() const;
    void setPluginPaths(const QStringList &input);
    QAbstractItemModel *tableModel() const;
    Q_INVOKABLE void start();

signals:
    void pluginPathsChanged();

private slots:
    void pluginHandlerFinished(int column);

private:
    std::unique_ptr<GameTableModel> m_tableModel;
    QStringList m_pluginPaths;
    std::unique_ptr<PluginHandler> m_runningPlugin;
    QList<QVariantList> m_gameTable;
    bool m_leftTurn{true};
    static const QVariant m_leftColor;
    static const QVariant m_rightColor;
};

#endif // GAMERUNNER_H
