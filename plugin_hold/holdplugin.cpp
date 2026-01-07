#include "holdplugin.h"

#include <QRandomGenerator>
#include <QThread>

void HoldPlugin::run(const QList<QVariantList> &input, const QVariant &ownType)
{
    const auto columnCount = input.size();
    QList<qsizetype> nonFullColumns;
    for (qsizetype column = 0; column < columnCount; ++column) {
        if (hasEmpty(input.at(column)))
            nonFullColumns.append(column);
    }
    // Hold
    QMutexLocker lock(&m_mutex);
    while (!m_timedOut) {
        lock.unlock();
        QThread::currentThread()->sleep(std::chrono::milliseconds{5});
        lock.relock();
    }
    // Do move
    if (!nonFullColumns.empty()) {
        const auto selectedColumn = QRandomGenerator::global()->bounded(nonFullColumns.size());
        emit movePerformed(nonFullColumns.at(selectedColumn), ownType);
    }
    m_finished = true;
}

void HoldPlugin::timeoutReceived()
{
    QMutexLocker lock(&m_mutex);
    m_timedOut = true;
    while (!m_finished) {
        lock.unlock();
        QThread::currentThread()->sleep(std::chrono::milliseconds{5});
        lock.relock();
    }
}

bool HoldPlugin::hasEmpty(const QVariantList &column)
{
    for (const QVariant &row : column) {
        if (row.isNull())
            return true;
    }
    return false;
}
