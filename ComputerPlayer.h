#pragma once
#include <memory>
#include "Player.h"
#include "Strategy.h"

class ComputerPlayer : public Player {
public:
    ComputerPlayer(Mark mark, std::unique_ptr<Strategy> strategy);

    std::pair<int, int> chooseMove(const Board& board) override;
    bool isHuman() const override;

    void setStrategy(std::unique_ptr<Strategy> newStrategy);   

private:
    std::unique_ptr<Strategy> strategy;
};