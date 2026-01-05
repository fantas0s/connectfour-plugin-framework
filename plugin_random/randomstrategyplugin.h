#pragma once
#include "connectfourplugin.h"

#include <QMutex>
#include <QObject>

class RandomStrategyPlugin : public QObject, ConnectFourPluginInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID ConnectFourPluginInterface_iid FILE "random_plugin.json")
    Q_INTERFACES(ConnectFourPluginInterface)

public:
    QString displayName() const override;
    QString description() const override;
    void run(const QList<QVariantList> &input,
             const QVariant &ownType,
             MoveCallback cbFunc) override;
    void timeout() override;

private:
    QMutex mutex;
    bool timedOut{false};
    static bool hasEmpty(const QVariantList &column);
};
