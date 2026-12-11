#pragma once
#include "Player.h"

class HumanPlayer : public Player {
public:
    explicit HumanPlayer(Mark mark);

    std::pair<int, int> chooseMove(const Board& board) override;
    bool isHuman() const override;
};