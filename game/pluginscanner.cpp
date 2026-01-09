#include "pluginscanner.h"
#include "../interface/connectfourplugin.h"

#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QPluginLoader>

static QStringList pluginFileFilters()
{
#ifdef Q_OS_WIN
    return {"*.dll"};
#elif defined(Q_OS_MAC)
    return {"*.dylib"};
#else
    return {"*.so"};
#endif
}

PluginScanner::PluginScanner(QObject *parent)
    : QObject{parent}
    , m_loadingState{tr("Not loaded.")}
{}

QString PluginScanner::loadingState() const
{
    return m_loadingState;
}

QStringList PluginScanner::nameList() const
{
    return m_nameList;
}

int PluginScanner::leftIndex() const
{
    return m_leftIndex.value_or(-1);
}

void PluginScanner::setLeftIndex(int value)
{
    if (m_leftIndex.value_or(-1) != value) {
        m_leftIndex = value;
        emit leftIndexChanged();
        emit pluginPathsChanged();
    }
}

int PluginScanner::rightIndex() const
{
    return m_rightIndex.value_or(-1);
}

void PluginScanner::setRightIndex(int value)
{
    if (m_rightIndex.value_or(-1) != value) {
        m_rightIndex = value;
        emit rightIndexChanged();
        emit pluginPathsChanged();
    }
}

QStringList PluginScanner::pluginPaths() const
{
    if (m_leftIndex.has_value() && m_rightIndex.has_value()) {
        if (m_leftIndex.value() >= 0 && m_leftIndex.value() < m_pluginInfos.size()
            && m_rightIndex.value() >= 0 && m_rightIndex.value() < m_pluginInfos.size()) {
            return {m_pluginInfos.at(m_leftIndex.value()).filePath,
                    m_pluginInfos.at(m_rightIndex.value()).filePath};
        }
    }
    return {};
}

void PluginScanner::loadPlugins()
{
    m_nameList.clear();
    m_pluginInfos.clear();
    QDir pluginsDir(QCoreApplication::applicationDirPath() + "/../connectfour_plugins");
    if (!pluginsDir.exists()) {
        m_loadingState = tr("No plugins directory found at: %1").arg(pluginsDir.absolutePath());
    } else {
        QCoreApplication::addLibraryPath(pluginsDir.absolutePath());

        QStringList filters = pluginFileFilters();
        QDirIterator it(pluginsDir.absolutePath(),
                        filters,
                        QDir::Files | QDir::NoDotAndDotDot,
                        QDirIterator::Subdirectories);

        while (it.hasNext()) {
            const QString filePath = it.next();
            QPluginLoader loader(filePath);
            const QJsonObject md = loader.metaData(); // not loading

            const QString iid = md.value("IID").toString();
            if (iid != ConnectFourPluginInterface_iid)
                continue;

            const QJsonObject meta = md.value("MetaData").toObject();
            const QString name = meta.value("name").toString();
            const QString desc = meta.value("description").toString();

            PluginInfo entry;
            entry.filePath = filePath;
            entry.displayName = !name.isEmpty() ? name : QFileInfo(filePath).baseName();
            entry.description = desc;
            entry.iid = iid;
            entry.rawMeta = meta;

            m_pluginInfos.append(entry);
        }

        if (m_pluginInfos.empty()) {
            m_loadingState = tr("No compatible plugins found.");
        } else {
            m_pluginInfos.append(PluginInfo{"PLAYER", "Human player", {}, {}, {}});
            m_loadingState = tr("Found %1 plugin(s). Select two and click Load.")
                                 .arg(m_pluginInfos.size());
        }
        for (const auto &info : std::as_const(m_pluginInfos)) {
            m_nameList.append(info.displayName);
        }
        emit nameListChanged();
    }
    emit loadingStateChanged();
}
