#pragma once
#include "Strategy.h"

class MinimaxStrategy : public Strategy {
public:
    std::pair<int, int> chooseMove(const Board& board, Mark mark) override;

private:
    int minimax(Board& board, bool isMaximizing, Mark me, Mark opponent, int depth) const;
};