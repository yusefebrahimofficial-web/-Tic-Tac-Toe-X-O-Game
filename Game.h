#pragma once
#include <memory>
#include <utility>
#include "Board.h"
#include "Player.h"

class Game {
public:
    Game(std::unique_ptr<Player> playerX, std::unique_ptr<Player> playerO);

    bool playTurn(int row = -1, int col = -1);

    bool currentPlayerIsHuman() const;
    Mark currentMark() const;
    GameState getState() const;
    const Board& getBoard() const;

    void setPlayers(std::unique_ptr<Player> playerX, std::unique_ptr<Player> playerO);
    void setFirstMark(Mark mark);
    void newRound();
    void resetScore();

    int getScoreX() const;
    int getScoreO() const;
    int getDraws() const;

private:
    Board board;
    std::unique_ptr<Player> players[2];
    int currentIndex = 0;
    Mark firstMark = Mark::X;
    int scoreX = 0, scoreO = 0, draws = 0;
    bool resultCounted = false;

    void updateScore();
};