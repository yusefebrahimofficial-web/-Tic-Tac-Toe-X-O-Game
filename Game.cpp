#include "Game.h"

Game::Game(std::unique_ptr<Player> playerX, std::unique_ptr<Player> playerO) {
    players[0] = std::move(playerX);
    players[1] = std::move(playerO);
}

void Game::setPlayers(std::unique_ptr<Player> playerX, std::unique_ptr<Player> playerO) {
    players[0] = std::move(playerX);
    players[1] = std::move(playerO);
    scoreX = scoreO = draws = 0;
    newRound();
}

void Game::setFirstMark(Mark mark) {
    firstMark = mark;
    newRound();
}

bool Game::playTurn(int row, int col) {
    if (board.getState() != GameState::InProgress)
        return false;

    Player& p = *players[currentIndex];
    std::pair<int, int> move;

    if (p.isHuman()) {
        move = { row, col };
    }
    else {
        move = p.chooseMove(board);
    }

    if (!board.placeMark(move.first, move.second, p.getMark()))
        return false;

    currentIndex = 1 - currentIndex;
    updateScore();
    return true;
}

void Game::updateScore() {
    if (resultCounted) return;
    GameState s = board.getState();
    if (s == GameState::XWins) { scoreX++; resultCounted = true; }
    else if (s == GameState::OWins) { scoreO++; resultCounted = true; }
    else if (s == GameState::Draw) { draws++;  resultCounted = true; }
}

bool Game::currentPlayerIsHuman() const { return players[currentIndex]->isHuman(); }
Mark Game::currentMark() const { return players[currentIndex]->getMark(); }
GameState Game::getState() const { return board.getState(); }
const Board& Game::getBoard() const { return board; }

void Game::newRound() {
    board.reset();
    currentIndex = (firstMark == Mark::X) ? 0 : 1;
    resultCounted = false;
}

void Game::resetScore() {
    scoreX = scoreO = draws = 0;
    newRound();
}

int Game::getScoreX() const { return scoreX; }
int Game::getScoreO() const { return scoreO; }
int Game::getDraws() const { return draws; }