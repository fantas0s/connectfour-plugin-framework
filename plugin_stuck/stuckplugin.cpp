#include "StuckPlugin.h"

#include <QRandomGenerator>
#include <QThread>

void StuckPlugin::run(const QList<QVariantList> &input, const QVariant &ownType)
{
    const auto columnCount = input.size();
    QList<qsizetype> nonFullColumns;
    for (qsizetype column = 0; column < columnCount; ++column) {
        if (hasEmpty(input.at(column)))
            nonFullColumns.append(column);
    }
    // Do move
    if (!nonFullColumns.empty()) {
        const auto selectedColumn = QRandomGenerator::global()->bounded(nonFullColumns.size());
        emit movePerformed(nonFullColumns.at(selectedColumn), ownType);
    }
    // Hold forever
    QMutexLocker lock(&m_mutex);
    while (!m_timedOut) {
        lock.unlock();
        QThread::currentThread()->sleep(std::chrono::milliseconds{5});
        lock.relock();
    }
}

void StuckPlugin::timeoutReceived()
{
    // hold forever
    QMutexLocker lock(&m_mutex);
    while (!m_finished) {
        lock.unlock();
        QThread::currentThread()->sleep(std::chrono::milliseconds{5});
        lock.relock();
    }
}

bool StuckPlugin::hasEmpty(const QVariantList &column)
{
    for (const QVariant &row : column) {
        if (row.isNull())
            return true;
    }
    return false;
}
