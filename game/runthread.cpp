#include "runthread.h"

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
    // create plugin loader
    // set instance() to m_pluginInstance
    // connect signal to signal (direct connection)
    // call run()
    // disconnect signals
    m_pluginInstance = nullptr;
    // plugin loader destructor does the rest?
}
