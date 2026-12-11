#include "Board.h"

Board::Board() { reset(); }

void Board::reset() {
    for (auto& row : grid)
        row.fill(Mark::None);
}

bool Board::isValidPosition(int row, int col) const {
    return row >= 0 && row < 3 && col >= 0 && col < 3;
}

bool Board::isCellEmpty(int row, int col) const {
    return isValidPosition(row, col) && grid[row][col] == Mark::None;
}

Mark Board::getMark(int row, int col) const {
    if (!isValidPosition(row, col)) return Mark::None;
    return grid[row][col];
}

bool Board::placeMark(int row, int col, Mark mark) {
    if (mark == Mark::None || !isCellEmpty(row, col))
        return false;
    grid[row][col] = mark;
    return true;
}

void Board::clearCell(int row, int col) {
    if (isValidPosition(row, col))
        grid[row][col] = Mark::None;
}

bool Board::hasWon(Mark m) const {
    for (int i = 0; i < 3; i++) {
        if (grid[i][0] == m && grid[i][1] == m && grid[i][2] == m) return true;
        if (grid[0][i] == m && grid[1][i] == m && grid[2][i] == m) return true;
    }
    if (grid[0][0] == m && grid[1][1] == m && grid[2][2] == m) return true;
    if (grid[0][2] == m && grid[1][1] == m && grid[2][0] == m) return true;
    return false;
}

bool Board::isFull() const {
    for (const auto& row : grid)
        for (Mark cell : row)
            if (cell == Mark::None) return false;
    return true;
}

GameState Board::getState() const {
    if (hasWon(Mark::X)) return GameState::XWins;
    if (hasWon(Mark::O)) return GameState::OWins;
    if (isFull())        return GameState::Draw;
    return GameState::InProgress;
}