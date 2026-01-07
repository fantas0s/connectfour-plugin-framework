#include "fubarplugin.h"

FubarPlugin::FubarPlugin()
{
    qint64 loop = 1;
    while (loop > 0) {
        loop++;
    }
}

void FubarPlugin::run(const QList<QVariantList> &input, const QVariant &ownType)
{
    Q_UNUSED(input)
    Q_UNUSED(ownType)
}

void FubarPlugin::timeoutReceived() {}
