#pragma once
#include "../interface/connectfourplugin.h"

#include <QMutex>
#include <QObject>

class NullPlugin : public QObject, ConnectFourPluginInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID ConnectFourPluginInterface_iid FILE "null_plugin.json")
    Q_INTERFACES(ConnectFourPluginInterface)

public:
    void run(const QList<QVariantList> &input,
             const QVariant &ownType,
             MoveCallback cbFunc) override;
    void timeout() override;
};
