#pragma once
#include "../interface/connectfourplugin.h"

#include <QMutex>

class PredictivePlugin : public ConnectFourPluginInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID ConnectFourPluginInterface_iid FILE "predictive_plugin.json")
    Q_INTERFACES(ConnectFourPluginInterface)

public:
    void run(const QList<QVariantList> &input, const QVariant &ownType) override;
    void timeoutReceived() override;

private:
    enum class MoveType { NoSpace, Win, TimedOut, OnlyOne, Loss, Safe, AllSafe };
    struct ReturnedMove
    {
        MoveType type;
        int column;
    };

    QMutex m_mutex;
    QVariant m_otherType;
    std::atomic<bool> m_timedOut{false};
    bool m_finished{false};
    int m_columnCount{0};
    int findWinColumn(const QList<QVariantList> &input, const QVariant &ownType);
    ReturnedMove findBestMoveColumn(const QList<QVariantList> &input,
                                    const QVariant &ownType,
                                    int remainingIterations);
    static QList<QVariantList> applyMove(const QList<QVariantList> &input,
                                         const QVariant &ownType,
                                         int column);
    static bool isEmpty(const QList<QVariantList> &input);
    static bool hasEmpty(const QList<QVariantList> &input);
    static bool hasEmpty(const QVariantList &column);
    static bool topMostIs(const QVariantList &column, const QVariant &type);
    static QVariant findOpponent(const QList<QVariantList> &input, const QVariant &ownType);
    static bool hasWin(const QList<QVariantList> &input, const QVariant &type);
    static bool fourSameConnected(const QVariantList &column);
};
