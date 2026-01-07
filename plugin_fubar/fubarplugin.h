#pragma once
#include "../interface/connectfourplugin.h"

class FubarPlugin : public ConnectFourPluginInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID ConnectFourPluginInterface_iid FILE "fubar_plugin.json")
    Q_INTERFACES(ConnectFourPluginInterface)

public:
    FubarPlugin();
    void run(const QList<QVariantList> &input, const QVariant &ownType) override;
    void timeoutReceived() override;
};
