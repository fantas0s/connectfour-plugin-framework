#include "nullplugin.h"

#include <QRandomGenerator>
#include <QThread>

void NullPlugin::run(const QList<QVariantList> &input, const QVariant &ownType)
{
    Q_UNUSED(input)
    Q_UNUSED(ownType)
}

void NullPlugin::timeoutReceived() {}
