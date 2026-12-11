#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include "Game.h"

class GameUI {
public:
    explicit GameUI(Game& game);
    void run();

private:
    Game& game;
    sf::RenderWindow window;
    sf::Font font;
    sf::Clock computerClock;
    bool fontLoaded = false;
    bool vsComputer = true;
    bool dropdownOpen = false;
    bool computerWaiting = false;
    bool humanIsX = true;
    bool humanStarts = true;
    int difficulty = 2;

    static constexpr float kCell = 120.f;
    static constexpr float kBoardX = 60.f;
    static constexpr float kBoardY = 295.f;

    void handleEvents();
    void handleClick(sf::Vector2f p);
    void update();
    void draw();
    void applyConfig();
    void startNewRound();

    sf::Vector2f mousePosition() const;
    sf::FloatRect radioRect(int index) const;
    sf::FloatRect dropdownRect() const;
    sf::FloatRect optionRect(int index) const;
    sf::FloatRect sideRect(int index) const;
    sf::FloatRect startRect(int index) const;
    sf::FloatRect newRoundRect() const;
    sf::FloatRect resetRect() const;

    void drawModeSelector();
    void drawDifficulty();
    void drawChoices();
    void drawDropdownList();
    void drawBoard();
    void drawMark(Mark mark, float cx, float cy);
    void drawFooter();
    void drawToggle(const sf::FloatRect& rect, const std::string& label,
        bool selected, bool enabled);
    void drawButton(const sf::FloatRect& rect, const std::string& label,
        sf::Color base, sf::Color hover, sf::Color textColor);
    void drawLabel(const std::string& str, unsigned size, float x, float cy,
        sf::Color color, bool bold);
    void drawCentered(const std::string& str, unsigned size, float cx, float cy,
        sf::Color color, bool bold);

    std::string statusText() const;
    std::string scoreText() const;
    sf::Color statusColor() const;
};