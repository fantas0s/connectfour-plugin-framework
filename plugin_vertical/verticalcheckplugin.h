#pragma once
#include "../interface/connectfourplugin.h"

#include <QMutex>
#include <QObject>

class VerticalCheckPlugin : public ConnectFourPluginInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID ConnectFourPluginInterface_iid FILE "vertical_plugin.json")
    Q_INTERFACES(ConnectFourPluginInterface)

public:
    void run(const QList<QVariantList> &input, const QVariant &ownType) override;
    void timeoutReceived() override;

private:
    QMutex m_mutex;
    std::atomic<bool> m_timedOut{false};
    bool m_finished{false};
    static bool isEmpty(const QList<QVariantList> &input);
    static QVariant findOpponent(const QList<QVariantList> &input, const QVariant &ownType);
    static bool canBeMadeFour(const QVariantList &column, const QVariant &type);
    static int existingPileSize(const QVariantList &column, const QVariant &type);
    static int emptySlots(const QVariantList &column);
};
