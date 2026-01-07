#pragma once

#include <QJsonObject>
#include <QString>

struct PluginInfo
{
    QString filePath{};
    QString displayName{};
    QString description{};
    QString iid{};
    QJsonObject rawMeta{};
};
