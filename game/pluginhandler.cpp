#include "pluginhandler.h"
#include "timeoutcallerthread.h"

PluginHandler::PluginHandler(QObject *parent,
                             QStringView filePath,
                             const QList<QVariantList> &gameState,
                             const QVariant &type)
    : QObject{parent}
    , m_runThread{this, filePath, gameState, type}
    , m_columnCount{gameState.size()}
{}

void PluginHandler::run()
{
    if (!m_runThread.isRunning()) {
        connect(&m_runThread,
                &QThread::finished,
                this,
                &PluginHandler::runThreadFinished,
                Qt::ConnectionType::DirectConnection);
        m_timerId = startTimer(std::chrono::seconds{2});
        m_runThread.start();
    }
}

void PluginHandler::runThreadFinished()
{
    if (m_timerId)
        killTimer(m_timerId);
    if (m_timeoutThread.isNull()) {
        // no timeout thread running, this is last thread to finish
        emit finished(m_moveColumn.value_or(-1));
    }
}

void PluginHandler::timeoutThreadFinished()
{
    const bool sendSignal = !m_runThread.isRunning();
    m_timeoutThread.reset();
    if (sendSignal) {
        // no run thread running, this is last thread to finish
        emit finished(m_moveColumn.value_or(-1));
    }
}

void PluginHandler::moveFromWorker(int column, QVariant type)
{
    if (column >= 0 && column < m_columnCount)
        m_moveColumn = column;
    else
        m_moveColumn = std::nullopt;
}

void PluginHandler::timerEvent(QTimerEvent *event)
{
    if (m_runThread.isRunning()) {
        m_timeoutThread.reset(new TimeoutCallerThread(this, &m_runThread));
        connect(m_timeoutThread.get(),
                &QThread::finished,
                this,
                &PluginHandler::timeoutThreadFinished,
                Qt::ConnectionType::DirectConnection);
        m_timeoutThread->start();
    } else {
        // final timeout. Send finished with -1 as we got no value.
        killTimer(m_timerId);
        m_timerId = 0;
        emit finished(-1);
    }
}
