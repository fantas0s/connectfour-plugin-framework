#include "runthread.h"

#include <QPluginLoader>

RunThread::RunThread(QObject *parent,
                     QStringView filePath,
                     const QList<QVariantList> &gameState,
                     const QVariant &type)
    : QThread{parent}
    , m_filePath{filePath}
    , m_gameState{gameState}
    , m_type{type}
{}

void RunThread::timeoutReceived()
{
    if (m_pluginInstance) {
        m_pluginInstance->timeoutReceived();
    }
}

void RunThread::run()
{
    QPluginLoader loader(m_filePath);
    m_pluginInstance = qobject_cast<ConnectFourPluginInterface *>(loader.instance());
    if (m_pluginInstance) {
        connect(m_pluginInstance,
                &ConnectFourPluginInterface::movePerformed,
                this,
                &RunThread::moveToPerform,
                Qt::ConnectionType::DirectConnection);
        m_pluginInstance->run(m_gameState, m_type);
        disconnect(m_pluginInstance,
                   &ConnectFourPluginInterface::movePerformed,
                   this,
                   &RunThread::moveToPerform);
        m_pluginInstance = nullptr;
    }
}
