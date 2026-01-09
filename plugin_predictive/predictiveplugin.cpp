#include "predictiveplugin.h"

#include <QThread>

void PredictivePlugin::run(const QList<QVariantList> &input, const QVariant &ownType)
{
    m_columnCount = input.size();
    std::optional<int> selectedColumn;
    if (isEmpty(input)) {
        // place at middle
        selectedColumn = m_columnCount / 2;
    }
    if (!m_timedOut && !selectedColumn.has_value()) {
        m_otherType = findOpponent(input, ownType);
        const auto bestMove = findBestMoveColumn(input, ownType, 3); // iterate three levels
        if (bestMove.column >= 0) {
            selectedColumn = bestMove.column;
        } else {
            // Do we have only rejected options?
            if (hasEmpty(input)) {
                // select first available column
                for (int columnIdx = m_columnCount - 1; columnIdx >= 0; --columnIdx) {
                    if (hasEmpty(input.at(columnIdx))) {
                        selectedColumn = columnIdx;
                        break;
                    }
                }
            }
        }
    }
    if (selectedColumn.has_value()) {
        emit movePerformed(selectedColumn.value(), ownType);
    }
    QMutexLocker lock(&m_mutex);
    m_finished = true;
}

void PredictivePlugin::timeoutReceived()
{
    QMutexLocker lock(&m_mutex);
    m_timedOut = true;
    while (!m_finished) {
        lock.unlock();
        QThread::currentThread()->sleep(std::chrono::milliseconds{5});
        lock.relock();
    }
}

int PredictivePlugin::findWinColumn(const QList<QVariantList> &input, const QVariant &ownType)
{
    if (hasEmpty(input)) {
        for (int columnIdx = m_columnCount - 1; columnIdx >= 0; --columnIdx) {
            if (hasEmpty(input.at(columnIdx))) {
                const QList<QVariantList> nextStage = applyMove(input, ownType, columnIdx);
                if (hasWin(nextStage, ownType))
                    return columnIdx; // we win with this move
                // else continue
            }
            if (m_timedOut)
                break;
        }
    }
    return -1; // no column that would grant win
}

PredictivePlugin::ReturnedMove PredictivePlugin::findBestMoveColumn(const QList<QVariantList> &input,
                                                                    const QVariant &ownType,
                                                                    int remainingIterations)
{
    if (!hasEmpty(input)) {
        // no more moves.
        return {MoveType::NoSpace, -1};
    }
    const int winColumn = findWinColumn(input, ownType);
    if (winColumn >= 0)
        return {MoveType::Win, winColumn};
    if (m_timedOut)
        return {MoveType::TimedOut, -1};
    ReturnedMove returnValue{MoveType::TimedOut, -1};
    QList<int> possibleMoves;
    for (int columnIdx = m_columnCount - 1; columnIdx >= 0; --columnIdx) {
        if (hasEmpty(input.at(columnIdx))) {
            possibleMoves.append(columnIdx);
        }
    }
    // No win yet. Move to test opponent's moves.
    const auto opponentType = m_otherType;
    m_otherType = ownType;
    QList<int> rejectedMoves;
    std::optional<int> allowedMove;
    for (const auto &columnIdx : possibleMoves) {
        // do move
        const QList<QVariantList> afterOwnMove = applyMove(input, ownType, columnIdx);
        if (possibleMoves.size() == 1 && !hasEmpty(afterOwnMove)) {
            // our move is last
            returnValue = {MoveType::OnlyOne, columnIdx};
            break;
        }
        const int opponentColumn = findWinColumn(afterOwnMove, opponentType);
        // if timeout happened in previous, break here.
        if (m_timedOut)
            break;
        if (opponentColumn >= 0) {
            // Opponent would win if we did this
            rejectedMoves.append(columnIdx);
        } else {
            // Store something in case of timeout
            allowedMove = columnIdx;
        }
    }
    // out of opponent mode
    m_otherType = opponentType;
    if (returnValue.column >= 0)
        return returnValue;
    if (m_timedOut) {
        return {MoveType::TimedOut, allowedMove.value_or(-1)};
    }
    for (const auto &columnIdx : rejectedMoves) {
        possibleMoves.removeAll(columnIdx);
    }
    if (possibleMoves.empty()) {
        // no more valid moves
        return {MoveType::Loss, -1};
    }
    if (possibleMoves.size() == 1) {
        // Only one valid move
        return {MoveType::OnlyOne, possibleMoves.front()};
    }
    if (remainingIterations > 0) {
        // Back to opponent mode
        m_otherType = ownType;
        QList<int> opponentWinColumns;
        for (const auto &columnIdx : possibleMoves) {
            // test best move
            const QList<QVariantList> afterOwnMove = applyMove(input, ownType, columnIdx);
            const auto opponentResult = findBestMoveColumn(afterOwnMove,
                                                           opponentType,
                                                           remainingIterations - 1);
            switch (opponentResult.type) {
            case MoveType::Loss:
            case MoveType::NoSpace:
                // Opponent loses with this or has no space for move after this. Choose this.
                returnValue = {MoveType::Win, columnIdx};
                break;
            case MoveType::Win:
                // Opponent wins with this. Do not choose this.
                opponentWinColumns.append(columnIdx);
                break;
            case MoveType::OnlyOne:
                // opponent is left with only one move and it is not a winning move. Possibly a safe choice.
                if (returnValue.type != MoveType::Win)
                    returnValue = {MoveType::Safe, columnIdx};
                break;
            case MoveType::Safe:
            case MoveType::AllSafe:
            case MoveType::TimedOut:
            default:
                // Not a problem so leave them for now.
                break;
            }
            if (returnValue.type == MoveType::Win)
                break;
            if (m_timedOut)
                break;
        }
        if (returnValue.column >= 0)
            return returnValue;
        // out of opponent mode
        m_otherType = opponentType;
        for (const auto &columnIdx : opponentWinColumns) {
            possibleMoves.removeAll(columnIdx);
        }
        if (possibleMoves.empty()) {
            // opponent wins in all scenarios
            return {MoveType::Loss, -1};
        }
        if (m_timedOut)
            return {MoveType::TimedOut, -1};
        if (possibleMoves.size() == 1)
            return {MoveType::OnlyOne, possibleMoves.front()};
    }
    // no definite move found, so place on top of opponent's piece if possible
    for (const auto &columnIdx : possibleMoves) {
        if (hasEmpty(input.at(columnIdx)) && topMostIs(input.at(columnIdx), opponentType))
            return {MoveType::Safe, columnIdx};
    }
    return {MoveType::AllSafe, -1};
}

QList<QVariantList> PredictivePlugin::applyMove(const QList<QVariantList> &input,
                                                const QVariant &ownType,
                                                int column)
{
    QList<QVariantList> returnValue{input};
    auto &returnColumn = returnValue[column];
    for (auto it = returnColumn.rbegin(); it != returnColumn.rend(); ++it) {
        if (it->isNull()) {
            *it = ownType;
            break;
        }
    }
    return returnValue;
}

bool PredictivePlugin::isEmpty(const QList<QVariantList> &input)
{
    for (const auto &column : input) {
        for (const auto &row : column) {
            if (!row.isNull())
                return false;
        }
    }
    return true;
}

bool PredictivePlugin::hasEmpty(const QList<QVariantList> &input)
{
    for (const auto &column : input) {
        if (column.contains(QVariant{}))
            return true;
    }
    return false;
}

bool PredictivePlugin::hasEmpty(const QVariantList &column)
{
    return column.contains(QVariant{});
}

bool PredictivePlugin::topMostIs(const QVariantList &column, const QVariant &type)
{
    for (const auto &row : column) {
        if (!row.isNull()) {
            if (row == type)
                return true;
            else
                return false;
        }
    }
    return false;
}

QVariant PredictivePlugin::findOpponent(const QList<QVariantList> &input, const QVariant &ownType)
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

bool PredictivePlugin::hasWin(const QList<QVariantList> &input, const QVariant &type)
{
    const auto columnCount = input.size();
    const auto rowCount = input.front().size();
    // check columns
    for (const auto &column : input) {
        if (fourSameConnected(column))
            return true;
    }
    // check rows
    for (int idx = 0; idx < rowCount; ++idx) {
        QVariantList row;
        for (const auto &column : input) {
            row.append(column.at(idx));
        }
        if (fourSameConnected(row))
            return true;
    }
    // check decreasing diagonals
    QList<QVariantList> diagonals;
    for (int idx = rowCount - 1; idx >= 0; --idx) {
        QVariantList diagonal;
        int currentRow = idx;
        for (const QVariantList &column : input) {
            diagonal.append(column.at(currentRow));
            currentRow++;
            if (currentRow >= rowCount)
                break;
        }
        diagonals.append(diagonal);
    }
    for (int columnIdx = 0; columnIdx < columnCount; ++columnIdx) {
        QVariantList diagonal;
        for (int rowIdx = 0; rowIdx < rowCount; ++rowIdx) {
            const int columnToRead = columnIdx + rowIdx;
            if (columnToRead >= columnCount)
                break;
            diagonal.append(input.at(columnToRead).at(rowIdx));
        }
        diagonals.append(diagonal);
    }
    for (const auto &diagonal : diagonals) {
        if (fourSameConnected(diagonal))
            return true;
    }
    // check increasing diagonals
    for (int rowIdx = 0; rowIdx < rowCount; ++rowIdx) {
        QVariantList diagonal;
        int currentRow = rowIdx;
        for (const QVariantList &column : input) {
            diagonal.append(column.at(currentRow));
            currentRow--;
            if (currentRow < 0)
                break;
        }
        diagonals.append(diagonal);
    }
    // add increasing diagonals ending to last column
    for (int columnIdx = columnCount - rowCount; columnIdx < columnCount; ++columnIdx) {
        QVariantList diagonal;
        for (int rowIdx = rowCount - 1; rowIdx >= 0; --rowIdx) {
            const int columnToRead = columnIdx + (rowCount - rowIdx - 1);
            if (columnToRead >= columnCount)
                break;
            diagonal.append(input.at(columnToRead).at(rowIdx));
        }
        diagonals.append(diagonal);
    }
    for (const auto &diagonal : diagonals) {
        if (fourSameConnected(diagonal))
            return true;
    }
    return false; // no winner yet
}

bool PredictivePlugin::fourSameConnected(const QVariantList &column)
{
    if (column.size() < 4)
        return false;
    for (int idx = 0; idx <= (column.size() - 4); ++idx) {
        if (!column.at(idx).isNull() && column.at(idx) == column.at(idx + 1)
            && column.at(idx) == column.at(idx + 2) && column.at(idx) == column.at(idx + 3))
            return true;
    }
    return false;
}
