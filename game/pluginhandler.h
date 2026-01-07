#pragma once
#include "runthread.h"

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
    void timerEvent(QTimerEvent *event) override;
    RunThread m_runThread;
    QScopedPointer<QThread> m_timeoutThread;
    qsizetype m_columnCount;
    std::optional<int> m_moveColumn;
    int m_timerId{0};
};
