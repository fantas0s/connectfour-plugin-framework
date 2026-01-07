#include "pluginhandler.h"
#include "timeoutcallerthread.h"

PluginHandler::PluginHandler(QObject *parent,
                             QStringView filePath,
                             const QList<QVariantList> &gameState,
                             const QVariant &type)
    : QObject{parent}
    , m_runThread{new RunThread(filePath, gameState, type)}
    , m_columnCount{gameState.size()}
{}

void PluginHandler::run()
{
    if (!m_runThread->isRunning()) {
        m_timerId = startTimer(std::chrono::seconds{1});
        connect(m_runThread,
                &RunThread::moveToPerform,
                this,
                &PluginHandler::moveFromWorker,
                Qt::DirectConnection);
        connect(m_runThread,
                &QThread::finished,
                this,
                &PluginHandler::runThreadFinished,
                Qt::ConnectionType::DirectConnection);
        m_runThread->start();
    }
}

void PluginHandler::runThreadFinished()
{
    disconnect(m_runThread, &RunThread::moveToPerform, this, &PluginHandler::moveFromWorker);
    m_runThread->deleteLater();
    m_runThread = nullptr;
}

void PluginHandler::timeoutThreadFinished()
{
    m_timeoutThread->deleteLater();
    m_timeoutThread = nullptr;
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
        // timeout thread timed out. This only happens if the thread is stuck.
        killTimer(m_timerId);
        m_timerId = 0;
        killRunThreadIfRunning();
        // Forcefully kill the timeout thread too
        m_timeoutThread->terminate();
        m_timeoutThread->wait(QDeadlineTimer{std::chrono::seconds{1}});
        m_timeoutThread->deleteLater();
        m_timeoutThread = nullptr;
        emit finished(-1);
    } else {
        // no timeout thread running. Has there been?
        if (m_runTimedOut) {
            // Run has timed out already once (but timeout thread did not time out)
            killTimer(m_timerId);
            m_timerId = 0;
            if (m_runThread && m_runThread->isRunning()) {
                // Run thread is still stuck. Terminate it.
                killRunThreadIfRunning();
                emit finished(-1);
            } else {
                // but the run thread has finished now (timeout worked). Send move.
                if (m_runThread) {
                    m_runThread->deleteLater();
                    m_runThread = nullptr;
                }
                emit finished(m_moveColumn.value_or(-1));
            }
        } else {
            // no timout from run yet.
            if (m_runThread && m_runThread->isRunning()) {
                // running timed out
                m_runTimedOut = true;
                m_timeoutThread = new TimeoutCallerThread(m_runThread);
                connect(m_timeoutThread,
                        &QThread::finished,
                        this,
                        &PluginHandler::timeoutThreadFinished,
                        Qt::ConnectionType::DirectConnection);
                m_timeoutThread->start();
                // keep timer running as it will track timeout of the timeout thread now.
            } else {
                // run has finished. Send move.
                killTimer(m_timerId);
                m_timerId = 0;
                emit finished(m_moveColumn.value_or(-1));
            }
        }
    }
}

void PluginHandler::killRunThreadIfRunning()
{
    if (m_runThread) {
        if (m_runThread->isRunning()) {
            // At this point we know the thread is stuck. Terminate it.
            m_runThread->terminate();
            m_runThread->wait(QDeadlineTimer{std::chrono::seconds{1}});
        }
        m_runThread->deleteLater();
        m_runThread = nullptr;
    }
}
