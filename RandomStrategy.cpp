#include "RandomStrategy.h"
#include <random>
#include <vector>

std::pair<int, int> RandomStrategy::chooseMove(const Board& board, Mark) {
    std::vector<std::pair<int, int>> empty;
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (board.isCellEmpty(r, c))
                empty.push_back({ r, c });

    if (empty.empty()) return { -1, -1 };

    static std::mt19937 gen{ std::random_device{}() };
    std::uniform_int_distribution<size_t> dist(0, empty.size() - 1);
    return empty[dist(gen)];
}