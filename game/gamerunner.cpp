#include "gamerunner.h"
#include "gametablemodel.h"

#include <QColor>
#include <QFileInfo>

static constexpr int s_columns{7};
static constexpr int s_rows{6};
static const auto s_playerPluginUrl = QStringLiteral("PLAYER");

const QVariant GameRunner::m_leftColor{QColor{Qt::GlobalColor::red}};
const QVariant GameRunner::m_rightColor{QColor{Qt::GlobalColor::white}};

GameRunner::GameRunner(QObject *parent)
    : QObject{parent}
{
    m_gameState = tr("Not started");
    clearTable();
    m_tableModel = std::make_unique<GameTableModel>(m_gameTable);
}

QStringList GameRunner::pluginPaths() const
{
    QStringList paths;
    for (const auto &pluginInfo : m_pluginInfos) {
        paths.append(pluginInfo.filePath);
    }
    return paths;
}

void GameRunner::setPluginPaths(const QStringList &input)
{
    if (pluginPaths() != input) {
        m_pluginInfos.clear();
        for (const auto &path : input) {
            if (path == s_playerPluginUrl) {
                // Manual player instead of plugin
                m_pluginInfos.append(PluginInfo{path, "Human player", "Human player", {}, {}});
            } else {
                QPluginLoader loader(path);
                const QJsonObject md = loader.metaData(); // not loading
                const QString iid = md.value("IID").toString();
                const QJsonObject meta = md.value("MetaData").toObject();
                const QString name = meta.value("name").toString();
                const QString desc = meta.value("description").toString();

                PluginInfo entry;
                entry.filePath = path;
                entry.displayName = !name.isEmpty() ? name : QFileInfo(path).baseName();
                entry.description = desc;
                entry.iid = iid;
                entry.rawMeta = meta;

                m_pluginInfos.append(entry);
            }
        }
        emit pluginPathsChanged();
    }
}

bool GameRunner::invalidMove() const
{
    return m_invalidMove;
}

void GameRunner::setInvalidMove(bool value)
{
    if (m_invalidMove != value) {
        m_invalidMove = value;
        emit invalidMoveChanged();
    }
}

QAbstractItemModel *GameRunner::tableModel() const
{
    return m_tableModel.get();
}

bool GameRunner::gameRunning() const
{
    return m_gameRunning;
}

QString GameRunner::gameState() const
{
    return m_gameState;
}

QString GameRunner::leftPlayer() const
{
    if (m_pluginInfos.size() != 2)
        return {};
    return m_pluginInfos.at(0).description;
}

QString GameRunner::rightPlayer() const
{
    if (m_pluginInfos.size() != 2)
        return {};
    return m_pluginInfos.at(1).description;
}

bool GameRunner::userInputEnabled() const
{
    return m_userInputEnabled;
}

void GameRunner::start()
{
    if (m_pluginInfos.size() != 2) {
        qWarning() << "Not both plugin paths available!";
        return;
    }
    clearTable();
    m_leftTurn = true;
    emit playersChanged();
    m_gameRunning = true;
    emit gameRunningChanged();
    doNextMove();
}

void GameRunner::userClick(int column)
{
    if (m_userInputEnabled) {
        if (column >= 0 && column < m_gameTable.size() && m_gameTable.at(column).front().isNull()) {
            // Valid column.
            m_userInputEnabled = false;
            emit userInputEnabledChanged();
            pluginHandlerFinished(column);
        } else {
            m_invalidMove = true;
            emit invalidMoveChanged();
        }
    }
}

void GameRunner::pluginHandlerFinished(int column)
{
    m_runningPlugin.reset();
    const auto validMove = applyMove(column);
    if (validMove) {
        if (!gameWinner().isNull()) {
            m_gameState = tr("%1 wins!").arg(activePlayer());
            emit gameStateChanged();
            m_gameRunning = false;
            emit gameRunningChanged();
        } else if (!gameGridFull()) {
            m_leftTurn = !m_leftTurn;
            doNextMove();
        } else {
            m_gameState = tr("No more moves, draw!");
            emit gameStateChanged();
            m_gameRunning = false;
            emit gameRunningChanged();
        }
    } else {
        qWarning() << "No move from plugin, declaring winner.";
        m_gameState = tr("%1 did not make a move, %2 wins!").arg(activePlayer()).arg(waitingPlayer());
        emit gameStateChanged();
        m_gameRunning = false;
        emit gameRunningChanged();
    }
}

void GameRunner::clearTable()
{
    m_gameTable.clear();
    for (int column = 0; column < s_columns; ++column) {
        m_gameTable.append(QVariantList(s_rows, QVariant{}));
    }
    if (m_tableModel)
        m_tableModel->setGameState(m_gameTable);
}

QString GameRunner::activePlayer() const
{
    return m_leftTurn ? tr("Left player") : tr("Right player");
}

QString GameRunner::waitingPlayer() const
{
    return m_leftTurn ? tr("Right player") : tr("Left player");
}

void GameRunner::doNextMove()
{
    const auto filePath = m_pluginInfos.at(m_leftTurn ? 0 : 1).filePath;
    if (filePath == s_playerPluginUrl) {
        m_gameState = tr("%1's turn!").arg(activePlayer());
        emit gameStateChanged();
        m_userInputEnabled = true;
        emit userInputEnabledChanged();
    } else {
        m_gameState = tr("%1 is thinking...").arg(activePlayer());
        emit gameStateChanged();
        m_runningPlugin.reset();
        m_runningPlugin = std::make_unique<PluginHandler>(this,
                                                          filePath,
                                                          m_gameTable,
                                                          m_leftTurn ? m_leftColor : m_rightColor);
        connect(m_runningPlugin.get(),
                &PluginHandler::finished,
                this,
                &GameRunner::pluginHandlerFinished);
        m_runningPlugin->run();
    }
}

bool GameRunner::applyMove(int column)
{
    if (column >= 0 && column < m_gameTable.size()) {
        // Valid column. See if we can add in that column.
        QVariantList &columnRef = m_gameTable[column];
        for (int idx = columnRef.size() - 1; idx >= 0; --idx) {
            if (columnRef.at(idx).isNull()) {
                // has empty place
                columnRef[idx] = m_leftTurn ? m_leftColor : m_rightColor;
                m_tableModel->setGameState(m_gameTable);
                return true;
            }
        }
    }
    return false;
}

bool GameRunner::gameGridFull() const
{
    for (const auto &column : m_gameTable) {
        for (const QVariant &row : column) {
            if (row.isNull())
                return false;
        }
    }
    return true;
}

QVariant GameRunner::gameWinner() const
{
    // check columns
    for (const auto &column : m_gameTable) {
        const auto winner = fourSameConnected(column);
        if (!winner.isNull())
            return winner;
    }
    // check rows
    for (int idx = 0; idx < s_rows; ++idx) {
        QVariantList row;
        for (const auto &column : m_gameTable) {
            row.append(column.at(idx));
        }
        const auto winner = fourSameConnected(row);
        if (!winner.isNull())
            return winner;
    }
    // check decreasing diagonals
    QList<QVariantList> diagonals;
    for (int idx = s_rows - 1; idx >= 0; --idx) {
        QVariantList diagonal;
        int currentRow = idx;
        for (const QVariantList &column : m_gameTable) {
            diagonal.append(column.at(currentRow));
            currentRow++;
            if (currentRow >= s_rows)
                break;
        }
        diagonals.append(diagonal);
    }
    for (int columnIdx = 0; columnIdx < s_columns; ++columnIdx) {
        QVariantList diagonal;
        for (int rowIdx = 0; rowIdx < s_rows; ++rowIdx) {
            const int columnToRead = columnIdx + rowIdx;
            if (columnToRead >= s_columns)
                break;
            diagonal.append(m_gameTable.at(columnToRead).at(rowIdx));
        }
        diagonals.append(diagonal);
    }
    for (const auto &diagonal : diagonals) {
        const auto winner = fourSameConnected(diagonal);
        if (!winner.isNull())
            return winner;
    }
    // check increasing diagonals
    for (int rowIdx = 0; rowIdx < s_rows; ++rowIdx) {
        QVariantList diagonal;
        int currentRow = rowIdx;
        for (const QVariantList &column : m_gameTable) {
            diagonal.append(column.at(currentRow));
            currentRow--;
            if (currentRow < 0)
                break;
        }
        diagonals.append(diagonal);
    }
    // add increasing diagonals ending to last column
    for (int columnIdx = s_columns - s_rows; columnIdx < s_columns; ++columnIdx) {
        QVariantList diagonal;
        for (int rowIdx = s_rows - 1; rowIdx >= 0; --rowIdx) {
            const int columnToRead = columnIdx + (s_rows - rowIdx - 1);
            if (columnToRead >= s_columns)
                break;
            diagonal.append(m_gameTable.at(columnToRead).at(rowIdx));
        }
        diagonals.append(diagonal);
    }
    for (const auto &diagonal : diagonals) {
        const auto winner = fourSameConnected(diagonal);
        if (!winner.isNull())
            return winner;
    }
    return {}; // no winner yet
}

QVariant GameRunner::fourSameConnected(const QVariantList &list)
{
    if (list.size() < 4)
        return {};
    for (int idx = 0; idx <= (list.size() - 4); ++idx) {
        if (!list.at(idx).isNull() && list.at(idx) == list.at(idx + 1)
            && list.at(idx) == list.at(idx + 2) && list.at(idx) == list.at(idx + 3))
            return list.at(idx);
    }
    return {};
}
