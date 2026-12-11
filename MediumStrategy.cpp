#include "MediumStrategy.h"
#include "RandomStrategy.h"

bool MediumStrategy::findWinningMove(const Board& board, Mark mark,
    std::pair<int, int>& out) const {
    Board copy = board;   
    GameState winState = (mark == Mark::X) ? GameState::XWins : GameState::OWins;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (!copy.isCellEmpty(r, c)) continue;
            copy.placeMark(r, c, mark);
            bool wins = (copy.getState() == winState);
            copy.clearCell(r, c);
            if (wins) { out = { r, c }; return true; }
        }
    }
    return false;
}

std::pair<int, int> MediumStrategy::chooseMove(const Board& board, Mark mark) {
    std::pair<int, int> move;
    Mark opponent = (mark == Mark::X) ? Mark::O : Mark::X;

    if (findWinningMove(board, mark, move))     return move;   
    if (findWinningMove(board, opponent, move)) return move;   

    if (board.isCellEmpty(1, 1)) return { 1, 1 };              

    RandomStrategy random;                                     
    return random.chooseMove(board, mark);
}