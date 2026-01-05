#include "randomstrategyplugin.h"

#include <QRandomGenerator>

QString RandomStrategyPlugin::displayName() const
{
    return QStringLiteral("Random move strategy");
}

QString RandomStrategyPlugin::description() const
{
    return QStringLiteral("Makes a random next move.");
}

void RandomStrategyPlugin::run(const QList<QVariantList> &input,
                               const QVariant &ownType,
                               MoveCallback cbFunc)
{
    const auto columnCount = input.size();
    QList<qsizetype> nonFullColumns;
    for (qsizetype column = 0; column < columnCount; ++column) {
        {
            QMutexLocker lock(&mutex);
            if (timedOut)
                break;
        }
        if (hasEmpty(input.at(column)))
            nonFullColumns.append(column);
    }
    if (!nonFullColumns.empty()) {
        const auto selectedColumn = QRandomGenerator::global()->bounded(nonFullColumns.size());
        cbFunc(selectedColumn, ownType);
    }
}

void RandomStrategyPlugin::timeout()
{
    QMutexLocker lock(&mutex);
    timedOut = true;
}

bool RandomStrategyPlugin::hasEmpty(const QVariantList &column)
{
    for (const QVariant &row : column) {
        if (row.isNull())
            return true;
    }
    return false;
}
