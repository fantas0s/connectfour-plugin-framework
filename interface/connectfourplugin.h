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

    // current game state, this instance type and callback method. Must call cbFunc() before exit, if valid moves exist.
    virtual void run(const QList<QVariantList> &input, const QVariant &ownType, MoveCallback cbFunc)
        = 0;

    // direct connection, *must* call cbFunc(), break the ongoing run() and return immediately.
    virtual void timeout() = 0;
};

// MUST be globally unique. Bump this if you break the interface.
#define ConnectFourPluginInterface_iid "com.demo.ConnectFour.ConnectFourPlugin/1.0"
Q_DECLARE_INTERFACE(ConnectFourPluginInterface, ConnectFourPluginInterface_iid)
