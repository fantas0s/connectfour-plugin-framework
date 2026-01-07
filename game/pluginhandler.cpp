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
        m_timerId = startTimer(std::chrono::seconds{1});
        connect(&m_runThread, &RunThread::moveToPerform, this, &PluginHandler::moveFromWorker);
        m_runThread.start();
    }
}

void PluginHandler::timeoutThreadFinished()
{
    m_timeoutThread.reset();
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
    if (m_timeoutThread) {
        // timeout thread timed out. Send finished with -1 as we got no value.
        killTimer(m_timerId);
        m_timerId = 0;
        emit finished(-1);
    } else {
        // no timeout thread running yet.
        if (m_runThread.isRunning()) {
            // running timed out
            m_timeoutThread.reset(new TimeoutCallerThread(this, &m_runThread));
            connect(m_timeoutThread.get(),
                    &QThread::finished,
                    this,
                    &PluginHandler::timeoutThreadFinished,
                    Qt::ConnectionType::DirectConnection);
            m_timeoutThread->start();
        } else {
            // run has finished. Send move.
            emit finished(m_moveColumn.value_or(-1));
        }
    }
}
