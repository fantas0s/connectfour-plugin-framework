#pragma once
#include "../interface/connectfourplugin.h"

#include <QMutex>
#include <QObject>

class RandomStrategyPlugin : public QObject, ConnectFourPluginInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID ConnectFourPluginInterface_iid FILE "random_plugin.json")
    Q_INTERFACES(ConnectFourPluginInterface)

public:
    void run(const QList<QVariantList> &input,
             const QVariant &ownType,
             MoveCallback cbFunc) override;
    void timeout() override;

private:
    QMutex m_mutex;
    bool m_timedOut{false};
    bool m_finished{false};
    static bool hasEmpty(const QVariantList &column);
};
