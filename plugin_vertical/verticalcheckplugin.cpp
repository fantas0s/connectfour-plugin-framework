#include "verticalcheckplugin.h"

#include <QRandomGenerator>
#include <QThread>

void VerticalCheckPlugin::run(const QList<QVariantList> &input, const QVariant &ownType)
{
    const qsizetype columnCount = input.size();
    std::optional<int> selectedColumn;
    if (isEmpty(input)) {
        // place at middle
        selectedColumn = columnCount / 2;
    }
    if (!m_timedOut && !selectedColumn.has_value()) {
        // Can there be instant win?
        for (qsizetype column = 0; column < columnCount; ++column) {
            if (canBeMadeFour(input.at(column), ownType)) {
                selectedColumn = column;
                break;
            }
        }
    }
    if (!m_timedOut && !selectedColumn.has_value()) {
        // Would opponent get instant win if we don't intefere?
        const auto opponentType = findOpponent(input, ownType);
        for (qsizetype column = 0; column < columnCount; ++column) {
            if (canBeMadeFour(input.at(column), opponentType)) {
                selectedColumn = column;
                break;
            }
        }
    }
    if (!m_timedOut && !selectedColumn.has_value()) {
        // Find column that could house 4, does not do that yet and has tallest pile so far
        int currentSize = -2;
        for (qsizetype column = 0; column < columnCount; ++column) {
            const int existingSize = existingPileSize(input.at(column), ownType);
            const int emptySize = emptySlots(input.at(column));
            int compareSize;
            if ((existingSize + emptySize) > 3) {
                // this column could fit in 4
                compareSize = existingSize;
            } else {
                // this column could not fit 4, so do not select that
                if (emptySize > 0) {
                    // still can be used, so better than nothing.
                    compareSize = -1;
                } else {
                    // unusable
                    compareSize = -2;
                }
            }
            if (compareSize > currentSize) {
                selectedColumn = column;
                currentSize = compareSize;
            }
        }
    }
    if (selectedColumn.has_value()) {
        emit movePerformed(selectedColumn.value(), ownType);
    }
    QMutexLocker lock(&m_mutex);
    m_finished = true;
}

void VerticalCheckPlugin::timeoutReceived()
{
    QMutexLocker lock(&m_mutex);
    m_timedOut = true;
    while (!m_finished) {
        lock.unlock();
        QThread::currentThread()->sleep(std::chrono::milliseconds{5});
        lock.relock();
    }
}

bool VerticalCheckPlugin::isEmpty(const QList<QVariantList> &input)
{
    for (const auto &column : input) {
        for (const auto &row : column) {
            if (!row.isNull())
                return false;
        }
    }
    return true;
}

QVariant VerticalCheckPlugin::findOpponent(const QList<QVariantList> &input, const QVariant &ownType)
{
    for (const auto &column : input) {
        for (const auto &row : column) {
            if (!row.isNull() && row != ownType)
                return row;
        }
    }
    qCritical() << "No opponent found from non-empty grid!";
    return {};
}

bool VerticalCheckPlugin::canBeMadeFour(const QVariantList &column, const QVariant &type)
{
    return (existingPileSize(column, type) > 2 && emptySlots(column) > 0);
}

int VerticalCheckPlugin::existingPileSize(const QVariantList &column, const QVariant &type)
{
    int numOfOwn = 0;
    for (const auto &row : column) {
        if (row.isNull())
            continue;
        if (row != type)
            break;
        numOfOwn++;
    }
    return numOfOwn;
}

int VerticalCheckPlugin::emptySlots(const QVariantList &column)
{
    int numOfNull = 0;
    for (const auto &row : column) {
        if (!row.isNull())
            break;
        numOfNull++;
    }
    return numOfNull;
}
