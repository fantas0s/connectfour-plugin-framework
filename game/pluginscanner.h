#ifndef PLUGINSCANNER_H
#define PLUGINSCANNER_H

#include <QJsonObject>
#include <QObject>
#include <QQmlEngine>

class PluginScanner : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QString loadingState READ loadingState NOTIFY loadingStateChanged FINAL)
    Q_PROPERTY(QStringList nameList READ nameList NOTIFY nameListChanged FINAL)
    Q_PROPERTY(int leftIndex READ leftIndex WRITE setLeftIndex NOTIFY leftIndexChanged FINAL)
    Q_PROPERTY(int rightIndex READ rightIndex WRITE setRightIndex NOTIFY rightIndexChanged FINAL)
    Q_PROPERTY(QStringList pluginPaths READ pluginPaths NOTIFY pluginPathsChanged FINAL)
public:
    explicit PluginScanner(QObject *parent = nullptr);

    QString loadingState() const;
    QStringList nameList() const;
    int leftIndex() const;
    void setLeftIndex(int value);
    int rightIndex() const;
    void setRightIndex(int value);
    QStringList pluginPaths() const;

signals:
    void loadingStateChanged();
    void nameListChanged();
    void leftIndexChanged();
    void rightIndexChanged();
    void pluginPathsChanged();

public slots:
    void loadPlugins();

private:
    struct PluginInfo
    {
        QString filePath{};
        QString displayName{};
        QString description{};
        QString iid{};
        QJsonObject rawMeta{};
    };
    std::optional<int> m_leftIndex;
    std::optional<int> m_rightIndex;
    QString m_loadingState;
    QStringList m_nameList;
    QList<PluginInfo> m_pluginInfos;
};

#endif // PLUGINSCANNER_H
