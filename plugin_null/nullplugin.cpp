#include "nullplugin.h"

#include <QRandomGenerator>
#include <QThread>

void NullPlugin::run(const QList<QVariantList> &input, const QVariant &ownType, MoveCallback cbFunc)
{
    Q_UNUSED(input)
    Q_UNUSED(ownType)
    Q_UNUSED(cbFunc)
}

void NullPlugin::timeout() {}
