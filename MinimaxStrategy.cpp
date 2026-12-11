#include "MinimaxStrategy.h"
#include <algorithm>
#include <limits>

int MinimaxStrategy::minimax(Board& board, bool isMaximizing,
    Mark me, Mark opponent, int depth) const {
    GameState s = board.getState();
    GameState myWin = (me == Mark::X) ? GameState::XWins : GameState::OWins;
    GameState oppWin = (me == Mark::X) ? GameState::OWins : GameState::XWins;

    if (s == myWin)  return 10 - depth;   
    if (s == oppWin) return depth - 10;      
    if (s == GameState::Draw) return 0;

    int best = isMaximizing ? std::numeric_limits<int>::min()
        : std::numeric_limits<int>::max();

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (!board.isCellEmpty(r, c)) continue;

            board.placeMark(r, c, isMaximizing ? me : opponent);
            int score = minimax(board, !isMaximizing, me, opponent, depth + 1);
            board.clearCell(r, c);

            best = isMaximizing ? std::max(best, score) : std::min(best, score);
        }
    }
    return best;
}

std::pair<int, int> MinimaxStrategy::chooseMove(const Board& board, Mark mark) {
    Board copy = board;
    Mark opponent = (mark == Mark::X) ? Mark::O : Mark::X;

    int bestScore = std::numeric_limits<int>::min();
    std::pair<int, int> bestMove = { -1, -1 };

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (!copy.isCellEmpty(r, c)) continue;

            copy.placeMark(r, c, mark);
            int score = minimax(copy, false, mark, opponent, 1);
            copy.clearCell(r, c);

            if (score > bestScore) {
                bestScore = score;
                bestMove = { r, c };
            }
        }
    }
    return bestMove;
}