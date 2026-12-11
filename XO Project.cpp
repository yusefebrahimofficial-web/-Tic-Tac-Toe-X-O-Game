#include <memory>
#include "Game.h"
#include "HumanPlayer.h"
#include "ComputerPlayer.h"
#include "MinimaxStrategy.h"
#include "GameUI.h"

int main() {
    Game game(std::make_unique<HumanPlayer>(Mark::X),
        std::make_unique<ComputerPlayer>(Mark::O, std::make_unique<MinimaxStrategy>()));

    GameUI ui(game);
    ui.run();
    return 0;
}