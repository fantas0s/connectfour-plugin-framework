#pragma once
#include "runthread.h"

#include <QMutex>
#include <QObject>
#include <QVariant>

class PluginHandler : public QObject
{
    Q_OBJECT
public:
    explicit PluginHandler(QObject *parent,
                           QStringView filePath,
                           const QList<QVariantList> &gameState,
                           const QVariant &type);

public slots:
    void run();

signals:
    void finished(int column);

private slots:
    void runThreadFinished();
    void timeoutThreadFinished();
    void moveFromWorker(int column, QVariant type);

private:
    QMutex m_mutex;
    void timerEvent(QTimerEvent *event) override;
    void killRunThreadIfRunning();
    RunThread *m_runThread;
    QThread *m_timeoutThread{nullptr};
    qsizetype m_columnCount;
    std::optional<int> m_moveColumn;
    int m_timerId{0};
    bool m_runTimedOut{false};
};
