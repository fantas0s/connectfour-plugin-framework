#include "randomstrategyplugin.h"

#include <QRandomGenerator>
#include <QThread>

void RandomStrategyPlugin::run(const QList<QVariantList> &input,
                               const QVariant &ownType,
                               MoveCallback cbFunc)
{
    const auto columnCount = input.size();
    QList<qsizetype> nonFullColumns;
    for (qsizetype column = 0; column < columnCount; ++column) {
        {
            QMutexLocker lock(&m_mutex);
            if (m_timedOut)
                break;
        }
        if (hasEmpty(input.at(column)))
            nonFullColumns.append(column);
    }
    if (!nonFullColumns.empty()) {
        const auto selectedColumn = QRandomGenerator::global()->bounded(nonFullColumns.size());
        cbFunc(selectedColumn, ownType);
    }
    QMutexLocker lock(&m_mutex);
    m_finished = true;
}

void RandomStrategyPlugin::timeout()
{
    QMutexLocker lock(&m_mutex);
    m_timedOut = true;
    while (!m_finished) {
        lock.unlock();
        QThread::currentThread()->sleep(std::chrono::milliseconds{5});
        lock.relock();
    }
}

bool RandomStrategyPlugin::hasEmpty(const QVariantList &column)
{
    for (const QVariant &row : column) {
        if (row.isNull())
            return true;
    }
    return false;
}
