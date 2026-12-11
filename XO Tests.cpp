#include <iostream>
#include <cassert>
#include <functional>
#include <string>
#include "Board.h"
#include "RandomStrategy.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"

int passed = 0;

void run(const std::string& name, const std::function<void()>& test) {
    test();
    passed++;
    std::cout << "[PASS] " << name << "\n";
}

void fill(Board& b, const char* layout) {
    for (int i = 0; i < 9; i++) {
        Mark m = layout[i] == 'X' ? Mark::X : layout[i] == 'O' ? Mark::O : Mark::None;
        if (m != Mark::None) b.placeMark(i / 3, i % 3, m);
    }
}

int main() {
    for (int i = 0; i < 3; i++) {
        run("X wins row " + std::to_string(i), [i] {
            Board b;
            for (int c = 0; c < 3; c++) b.placeMark(i, c, Mark::X);
            assert(b.getState() == GameState::XWins);
            });
        run("O wins column " + std::to_string(i), [i] {
            Board b;
            for (int r = 0; r < 3; r++) b.placeMark(r, i, Mark::O);
            assert(b.getState() == GameState::OWins);
            });
    }

    run("X wins main diagonal", [] {
        Board b;
        for (int i = 0; i < 3; i++) b.placeMark(i, i, Mark::X);
        assert(b.getState() == GameState::XWins);
        });

    run("O wins anti diagonal", [] {
        Board b;
        for (int i = 0; i < 3; i++) b.placeMark(i, 2 - i, Mark::O);
        assert(b.getState() == GameState::OWins);
        });

    run("Draw on full board", [] {
        Board b;
        fill(b, "XOXXOOOXX");
        assert(b.getState() == GameState::Draw);
        });

    run("Empty board is in progress", [] {
        Board b;
        assert(b.getState() == GameState::InProgress);
        });

    run("Occupied cell is rejected", [] {
        Board b;
        assert(b.placeMark(0, 0, Mark::X));
        assert(!b.placeMark(0, 0, Mark::O));
        assert(b.getMark(0, 0) == Mark::X);
        });

    run("Out of range move is rejected", [] {
        Board b;
        assert(!b.placeMark(3, 0, Mark::X));
        assert(!b.placeMark(0, -1, Mark::X));
        });

    run("Reset clears the board", [] {
        Board b;
        b.placeMark(1, 1, Mark::X);
        b.reset();
        assert(b.isCellEmpty(1, 1));
        });

    run("Random picks an empty cell", [] {
        Board b;
        fill(b, "XOXOXO...");
        RandomStrategy s;
        auto m = s.chooseMove(b, Mark::X);
        assert(b.isCellEmpty(m.first, m.second));
        });

    run("Medium takes a winning move", [] {
        Board b;
        fill(b, "XX.OO....");
        MediumStrategy s;
        auto m = s.chooseMove(b, Mark::X);
        assert(m.first == 0 && m.second == 2);
        });

    run("Medium blocks opponent", [] {
        Board b;
        fill(b, "OO..X....");
        MediumStrategy s;
        auto m = s.chooseMove(b, Mark::X);
        assert(m.first == 0 && m.second == 2);
        });

    run("Minimax takes a winning move", [] {
        Board b;
        fill(b, "XX.OO....");
        MinimaxStrategy s;
        auto m = s.chooseMove(b, Mark::X);
        assert(m.first == 0 && m.second == 2);
        });

    run("Minimax never loses against Random", [] {
        for (int game = 0; game < 50; game++) {
            Board b;
            MinimaxStrategy hard;
            RandomStrategy easy;
            Mark turn = Mark::X;
            while (b.getState() == GameState::InProgress) {
                auto m = (turn == Mark::X) ? hard.chooseMove(b, turn)
                    : easy.chooseMove(b, turn);
                b.placeMark(m.first, m.second, turn);
                turn = (turn == Mark::X) ? Mark::O : Mark::X;
            }
            assert(b.getState() != GameState::OWins);
        }
        });

    std::cout << "\nAll " << passed << " tests passed.\n";
    return 0;
}