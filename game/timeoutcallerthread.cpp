#include "timeoutcallerthread.h"

TimeoutCallerThread::TimeoutCallerThread(QObject *parent, RunThread *runThread)
    : QThread{parent}
    , m_runThread{runThread}
{}

void TimeoutCallerThread::run()
{
    m_runThread->timeoutReceived();
}
