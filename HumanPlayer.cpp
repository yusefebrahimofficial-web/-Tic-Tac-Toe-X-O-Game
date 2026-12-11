#include "HumanPlayer.h"

HumanPlayer::HumanPlayer(Mark mark) : Player(mark) {}

std::pair<int, int> HumanPlayer::chooseMove(const Board&) {
    return { -1, -1 };   
}

bool HumanPlayer::isHuman() const { return true; }