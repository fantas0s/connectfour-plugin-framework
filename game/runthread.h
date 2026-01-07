#pragma once
#include "../interface/connectfourplugin.h"

#include <QThread>

class RunThread : public QThread
{
    Q_OBJECT
public:
    RunThread(QObject *parent,
              QStringView filePath,
              const QList<QVariantList> &gameState,
              const QVariant &type);
    void timeoutReceived();

signals:
    void moveToPerform(int column, QVariant type);

protected:
    void run() override;

private:
    ConnectFourPluginInterface *m_pluginInstance{nullptr};
    QString m_filePath;
    QList<QVariantList> m_gameState;
    QVariant m_type;
};
