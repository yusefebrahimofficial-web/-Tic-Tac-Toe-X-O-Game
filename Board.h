#pragma once
#include <array>

enum class Mark { None, X, O };
enum class GameState { InProgress, XWins, OWins, Draw };

class Board {
public:
    Board();

    bool placeMark(int row, int col, Mark mark);
    Mark getMark(int row, int col) const;
    bool isCellEmpty(int row, int col) const;
    GameState getState() const;
    void reset();

    void clearCell(int row, int col);

private:
    std::array<std::array<Mark, 3>, 3> grid;
    bool isValidPosition(int row, int col) const;
    bool hasWon(Mark mark) const;
    bool isFull() const;
};