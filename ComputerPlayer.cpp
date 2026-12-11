#include "ComputerPlayer.h"

ComputerPlayer::ComputerPlayer(Mark mark, std::unique_ptr<Strategy> strategy)
    : Player(mark), strategy(std::move(strategy)) {
}

std::pair<int, int> ComputerPlayer::chooseMove(const Board& board) {
    return strategy->chooseMove(board, getMark());
}

bool ComputerPlayer::isHuman() const { return false; }

void ComputerPlayer::setStrategy(std::unique_ptr<Strategy> newStrategy) {
    strategy = std::move(newStrategy);
}