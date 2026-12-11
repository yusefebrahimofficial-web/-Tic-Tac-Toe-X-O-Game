#pragma once
#include "Strategy.h"

class RandomStrategy : public Strategy {
public:
    std::pair<int, int> chooseMove(const Board& board, Mark mark) override;
};