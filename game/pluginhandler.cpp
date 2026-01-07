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
    QMutexLocker lock(&m_mutex);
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
    QMutexLocker lock(&m_mutex);
    disconnect(m_runThread, &RunThread::moveToPerform, this, &PluginHandler::moveFromWorker);
    m_runThread->deleteLater();
    m_runThread = nullptr;
}

void PluginHandler::timeoutThreadFinished()
{
    QMutexLocker lock(&m_mutex);
    m_timeoutThread->deleteLater();
    m_timeoutThread = nullptr;
}

void PluginHandler::moveFromWorker(int column, QVariant type)
{
    QMutexLocker lock(&m_mutex);
    if (column >= 0 && column < m_columnCount)
        m_moveColumn = column;
    else
        m_moveColumn = std::nullopt;
}

void PluginHandler::timerEvent(QTimerEvent *event)
{
    QMutexLocker lock(&m_mutex);
    if (m_timeoutThread) {
        // timeout thread timed out. This only happens if the thread is stuck.
        killTimer(m_timerId);
        m_timerId = 0;
        // Unlock before termination
        lock.unlock();
        killRunThreadIfRunning();
        lock.relock();
        if (m_timeoutThread) {
            // Forcefully kill the timeout thread too. This may cause direct function call so release mutex.
            lock.unlock();
            m_timeoutThread->terminate();
            lock.relock();
            if (m_timeoutThread) {
                lock.unlock();
                m_timeoutThread->wait(QDeadlineTimer{std::chrono::seconds{1}});
                lock.relock();
                if (m_timeoutThread) {
                    m_timeoutThread->deleteLater();
                    m_timeoutThread = nullptr;
                }
            }
        }
        // unlock before exit
        lock.unlock();
        emit finished(-1);
    } else {
        // no timeout thread running. Has there been?
        if (m_runTimedOut) {
            // Run has timed out already once (but timeout thread did not time out)
            killTimer(m_timerId);
            m_timerId = 0;
            if (m_runThread && m_runThread->isRunning()) {
                // Run thread is still stuck. Terminate it.
                // Unlock before termination
                lock.unlock();
                killRunThreadIfRunning();
                emit finished(-1);
            } else {
                // but the run thread has finished now (timeout worked). Send move.
                if (m_runThread) {
                    m_runThread->deleteLater();
                    m_runThread = nullptr;
                }
                // unlock before exit
                lock.unlock();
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
                // unlock before exit
                lock.unlock();
                emit finished(m_moveColumn.value_or(-1));
            }
        }
    }
}

void PluginHandler::killRunThreadIfRunning()
{
    QMutexLocker lock(&m_mutex);
    if (m_runThread) {
        disconnect(m_runThread, &RunThread::moveToPerform, this, &PluginHandler::moveFromWorker);
        if (m_runThread->isRunning()) {
            // At this point we know the thread is stuck. Terminate it. This may cause direct function call so release mutex.
            lock.unlock();
            m_runThread->terminate();
            lock.relock();
            if (m_runThread) {
                lock.unlock();
                m_runThread->wait(QDeadlineTimer{std::chrono::seconds{1}});
                lock.relock();
                if (m_runThread) {
                    m_runThread->deleteLater();
                    m_runThread = nullptr;
                }
            }
        } else {
            m_runThread->deleteLater();
            m_runThread = nullptr;
        }
    }
}
