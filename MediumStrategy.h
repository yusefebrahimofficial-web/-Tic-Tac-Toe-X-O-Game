#pragma once
#include "Strategy.h"

class MediumStrategy : public Strategy {
public:
    std::pair<int, int> chooseMove(const Board& board, Mark mark) override;

private:
    bool findWinningMove(const Board& board, Mark mark, std::pair<int, int>& out) const;
};