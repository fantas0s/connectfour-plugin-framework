#include "timeoutcallerthread.h"

TimeoutCallerThread::TimeoutCallerThread(RunThread *runThread)
    : QThread{nullptr}
    , m_runThread{runThread}
{}

void TimeoutCallerThread::run()
{
    if (m_runThread)
        m_runThread->timeoutReceived();
}
