#pragma once
#include <utility>
#include "Board.h"

class Strategy {
public:
    virtual ~Strategy() = default;
    virtual std::pair<int, int> chooseMove(const Board& board, Mark mark) = 0;
};