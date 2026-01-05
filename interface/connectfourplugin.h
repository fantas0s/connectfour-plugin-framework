#pragma once

#include <QString>
#include <QVariant>
#include <QtPlugin>

// Keep interfaces small and stable across versions.
// Avoid throwing exceptions across the plugin boundary.
class ConnectFourPluginInterface
{
public:
    using MoveCallback = void (*)(int, QVariant);
    virtual ~ConnectFourPluginInterface() = default;

    // Display information the host can show before loading.
    virtual QString displayName() const = 0;
    virtual QString description() const = 0;

    // current game state and callback method
    virtual void run(const QList<QVariantList> &input, const QVariant &ownType, MoveCallback cbFunc)
        = 0;

    // direct connection, *must* return immediately and break the ongoing run(), calling move()
    virtual void timeout() = 0;
};

// MUST be globally unique. Bump this if you break the interface.
#define ConnectFourPluginInterface_iid "com.demo.ConnectFour.ConnectFourPlugin/1.0"
Q_DECLARE_INTERFACE(ConnectFourPluginInterface, ConnectFourPluginInterface_iid)
