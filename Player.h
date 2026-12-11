#pragma once
#include <utility>
#include "Board.h"

class Player {
public:
    explicit Player(Mark mark) : mark(mark) {}
    virtual ~Player() = default;

    virtual std::pair<int, int> chooseMove(const Board& board) = 0;
    virtual bool isHuman() const = 0;

    Mark getMark() const { return mark; }

private:
    Mark mark;
};