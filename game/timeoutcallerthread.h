#pragma once
#include "runthread.h"

#include <QThread>

class TimeoutCallerThread : public QThread
{
public:
    explicit TimeoutCallerThread(QObject *parent, RunThread *runThread);

protected:
    void run() override;

private:
    RunThread *m_runThread;
};
