#include "jamplugin.h"

void JamPlugin::run(const QList<QVariantList> &input, const QVariant &ownType)
{
    // never return
    qint64 loop = 1;
    while (loop > 0) {
        loop++;
    }
}

void JamPlugin::timeoutReceived()
{
    // hold forever
    qint64 loop = 1;
    while (loop > 0) {
        loop++;
    }
}
