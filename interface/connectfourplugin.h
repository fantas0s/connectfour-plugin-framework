#pragma once

#include <QString>
#include <QVariant>
#include <QtPlugin>

class ConnectFourPluginInterface : public QObject
{
    Q_OBJECT
public:
    virtual ~ConnectFourPluginInterface() = default;

    // current game state, this instance type and callback method. Must call cbFunc() before exit, if valid moves exist.
    virtual void run(const QList<QVariantList> &input, const QVariant &ownType) = 0;

public slots:
    // direct connection, *must* emit movePerformed(), break the ongoing run() and return immediately.
    virtual void timeoutReceived() = 0;

signals:
    void movePerformed(int, QVariant);
};

// MUST be globally unique. Bump this if you break the interface.
#define ConnectFourPluginInterface_iid "com.demo.ConnectFour.ConnectFourPlugin/1.1"
Q_DECLARE_INTERFACE(ConnectFourPluginInterface, ConnectFourPluginInterface_iid)
