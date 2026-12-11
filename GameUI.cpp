#include "GameUI.h"
#include <memory>
#include "HumanPlayer.h"
#include "ComputerPlayer.h"
#include "RandomStrategy.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"

namespace {
    const sf::Color kBackground(243, 238, 228);
    const sf::Color kCellColor(252, 249, 242);
    const sf::Color kCellHoverColor(235, 228, 213);
    const sf::Color kBorder(204, 195, 175);
    const sf::Color kAccent(44, 82, 130);
    const sf::Color kAccentHover(60, 104, 158);
    const sf::Color kSecondary(226, 218, 200);
    const sf::Color kSecondaryHover(213, 203, 182);
    const sf::Color kDisabled(234, 228, 214);
    const sf::Color kDisabledText(165, 157, 140);
    const sf::Color kText(48, 44, 38);
    const sf::Color kMuted(118, 110, 96);
    const sf::Color kXColor(38, 84, 140);
    const sf::Color kOColor(196, 84, 62);
    const sf::Color kDrawColor(176, 128, 40);
}

GameUI::GameUI(Game& g)
    : game(g),
    window(sf::VideoMode({ 480, 840 }), "XO Project for ENG Shahd",
        sf::Style::Titlebar | sf::Style::Close) {
    window.setFramerateLimit(60);
    fontLoaded = font.openFromFile("C:/Windows/Fonts/segoeui.ttf")
        || font.openFromFile("C:/Windows/Fonts/arial.ttf");
    applyConfig();
}

void GameUI::run() {
    while (window.isOpen()) {
        handleEvents();
        update();
        draw();
    }
}

void GameUI::handleEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        else if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouse->button == sf::Mouse::Button::Left)
                handleClick(sf::Vector2f(static_cast<float>(mouse->position.x),
                    static_cast<float>(mouse->position.y)));
        }
        else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::R)
                startNewRound();
        }
    }
}

void GameUI::handleClick(sf::Vector2f p) {
    if (dropdownOpen) {
        for (int i = 0; i < 3; i++) {
            if (optionRect(i).contains(p) && difficulty != i) {
                difficulty = i;
                applyConfig();
            }
        }
        dropdownOpen = false;
        return;
    }

    for (int i = 0; i < 2; i++) {
        if (radioRect(i).contains(p)) {
            bool newMode = (i == 1);
            if (newMode != vsComputer) {
                vsComputer = newMode;
                applyConfig();
            }
            return;
        }
    }

    if (vsComputer && dropdownRect().contains(p)) {
        dropdownOpen = true;
        return;
    }

    if (vsComputer) {
        for (int i = 0; i < 2; i++) {
            if (sideRect(i).contains(p)) {
                bool newSide = (i == 0);
                if (newSide != humanIsX) {
                    humanIsX = newSide;
                    applyConfig();
                }
                return;
            }
            if (startRect(i).contains(p)) {
                bool newStart = (i == 0);
                if (newStart != humanStarts) {
                    humanStarts = newStart;
                    applyConfig();
                }
                return;
            }
        }
    }

    if (newRoundRect().contains(p)) {
        startNewRound();
        return;
    }

    if (resetRect().contains(p)) {
        game.resetScore();
        computerWaiting = false;
        return;
    }

    if (game.getState() != GameState::InProgress || !game.currentPlayerIsHuman())
        return;

    float fx = p.x - kBoardX;
    float fy = p.y - kBoardY;
    if (fx < 0 || fy < 0) return;

    int col = static_cast<int>(fx / kCell);
    int row = static_cast<int>(fy / kCell);
    if (row > 2 || col > 2) return;

    game.playTurn(row, col);
}

void GameUI::update() {
    if (game.getState() != GameState::InProgress || game.currentPlayerIsHuman()) {
        computerWaiting = false;
        return;
    }

    if (!computerWaiting) {
        computerWaiting = true;
        computerClock.restart();
        return;
    }

    if (computerClock.getElapsedTime().asSeconds() >= 0.45f) {
        game.playTurn();
        computerWaiting = false;
    }
}

void GameUI::applyConfig() {
    Mark humanMark = (vsComputer && !humanIsX) ? Mark::O : Mark::X;
    Mark otherMark = (humanMark == Mark::X) ? Mark::O : Mark::X;

    std::unique_ptr<Player> human = std::make_unique<HumanPlayer>(humanMark);
    std::unique_ptr<Player> other;

    if (vsComputer) {
        std::unique_ptr<Strategy> strategy;
        if (difficulty == 0)      strategy = std::make_unique<RandomStrategy>();
        else if (difficulty == 1) strategy = std::make_unique<MediumStrategy>();
        else                      strategy = std::make_unique<MinimaxStrategy>();
        other = std::make_unique<ComputerPlayer>(otherMark, std::move(strategy));
    }
    else {
        other = std::make_unique<HumanPlayer>(otherMark);
    }

    std::unique_ptr<Player> playerX;
    std::unique_ptr<Player> playerO;
    if (humanMark == Mark::X) {
        playerX = std::move(human);
        playerO = std::move(other);
    }
    else {
        playerX = std::move(other);
        playerO = std::move(human);
    }

    game.setPlayers(std::move(playerX), std::move(playerO));

    Mark first = Mark::X;
    if (vsComputer)
        first = humanStarts ? humanMark : otherMark;
    game.setFirstMark(first);

    computerWaiting = false;
}

void GameUI::startNewRound() {
    game.newRound();
    computerWaiting = false;
}

sf::Vector2f GameUI::mousePosition() const {
    sf::Vector2i p = sf::Mouse::getPosition(window);
    return sf::Vector2f(static_cast<float>(p.x), static_cast<float>(p.y));
}

sf::FloatRect GameUI::radioRect(int index) const {
    return sf::FloatRect({ 30.f, 62.f + index * 36.f }, { 260.f, 28.f });
}

sf::FloatRect GameUI::dropdownRect() const {
    return sf::FloatRect({ 140.f, 148.f }, { 180.f, 38.f });
}

sf::FloatRect GameUI::optionRect(int index) const {
    return sf::FloatRect({ 140.f, 190.f + index * 38.f }, { 180.f, 38.f });
}

sf::FloatRect GameUI::sideRect(int index) const {
    return sf::FloatRect({ 140.f + index * 92.f, 200.f }, { 84.f, 34.f });
}

sf::FloatRect GameUI::startRect(int index) const {
    return sf::FloatRect({ 140.f + index * 92.f, 244.f }, { 84.f, 34.f });
}

sf::FloatRect GameUI::newRoundRect() const {
    return sf::FloatRect({ 30.f, 764.f }, { 205.f, 48.f });
}

sf::FloatRect GameUI::resetRect() const {
    return sf::FloatRect({ 245.f, 764.f }, { 205.f, 48.f });
}

void GameUI::draw() {
    window.clear(kBackground);
    drawModeSelector();
    drawDifficulty();
    drawChoices();
    drawBoard();
    drawFooter();
    if (dropdownOpen)
        drawDropdownList();
    window.display();
}

void GameUI::drawModeSelector() {
    drawLabel("Game mode", 20, 30.f, 36.f, kText, true);

    const char* names[2] = { "Player vs Player", "Player vs Computer" };
    for (int i = 0; i < 2; i++) {
        sf::FloatRect r = radioRect(i);
        bool selected = ((i == 1) == vsComputer);
        float cx = r.position.x + 12.f;
        float cy = r.position.y + r.size.y / 2.f;

        sf::CircleShape ring(10.f);
        ring.setPointCount(48);
        ring.setOrigin({ 10.f, 10.f });
        ring.setPosition({ cx, cy });
        ring.setFillColor(sf::Color::Transparent);
        ring.setOutlineThickness(2.f);
        ring.setOutlineColor(selected ? kAccent : kMuted);
        window.draw(ring);

        if (selected) {
            sf::CircleShape dot(5.f);
            dot.setPointCount(32);
            dot.setOrigin({ 5.f, 5.f });
            dot.setPosition({ cx, cy });
            dot.setFillColor(kAccent);
            window.draw(dot);
        }

        drawLabel(names[i], 18, r.position.x + 34.f, cy, selected ? kText : kMuted, false);
    }
}

void GameUI::drawDifficulty() {
    sf::FloatRect r = dropdownRect();
    bool enabled = vsComputer;
    bool hover = enabled && r.contains(mousePosition());

    drawLabel("Difficulty:", 18, 30.f, r.position.y + r.size.y / 2.f,
        enabled ? kText : kDisabledText, false);

    sf::RectangleShape box(r.size);
    box.setPosition(r.position);
    if (!enabled)                   box.setFillColor(kDisabled);
    else if (hover || dropdownOpen) box.setFillColor(kSecondaryHover);
    else                            box.setFillColor(kSecondary);
    box.setOutlineThickness(1.f);
    box.setOutlineColor(dropdownOpen ? kAccent : kBorder);
    window.draw(box);

    const char* levels[3] = { "Easy", "Medium", "Hard" };
    drawLabel(levels[difficulty], 18, r.position.x + 16.f, r.position.y + r.size.y / 2.f,
        enabled ? kText : kDisabledText, false);

    sf::CircleShape arrow(6.f, 3);
    arrow.setOrigin({ 6.f, 6.f });
    arrow.setRotation(sf::degrees(180.f));
    arrow.setPosition({ r.position.x + r.size.x - 22.f, r.position.y + r.size.y / 2.f });
    arrow.setFillColor(enabled ? kMuted : kDisabledText);
    window.draw(arrow);
}

void GameUI::drawToggle(const sf::FloatRect& rect, const std::string& label,
    bool selected, bool enabled) {
    bool hover = enabled && !dropdownOpen && rect.contains(mousePosition());

    sf::RectangleShape shape(rect.size);
    shape.setPosition(rect.position);
    if (!enabled)       shape.setFillColor(kDisabled);
    else if (selected)  shape.setFillColor(kAccent);
    else if (hover)     shape.setFillColor(kSecondaryHover);
    else                shape.setFillColor(kSecondary);
    window.draw(shape);

    sf::Color textColor = !enabled ? kDisabledText : selected ? sf::Color::White : kText;
    drawCentered(label, 17, rect.position.x + rect.size.x / 2.f,
        rect.position.y + rect.size.y / 2.f, textColor, true);
}

void GameUI::drawChoices() {
    bool enabled = vsComputer;
    drawLabel("Play as:", 18, 30.f, sideRect(0).position.y + 17.f,
        enabled ? kText : kDisabledText, false);
    drawLabel("First move:", 18, 30.f, startRect(0).position.y + 17.f,
        enabled ? kText : kDisabledText, false);

    drawToggle(sideRect(0), "X", humanIsX, enabled);
    drawToggle(sideRect(1), "O", !humanIsX, enabled);
    drawToggle(startRect(0), "Me", humanStarts, enabled);
    drawToggle(startRect(1), "Computer", !humanStarts, enabled);
}

void GameUI::drawDropdownList() {
    const char* levels[3] = { "Easy", "Medium", "Hard" };
    sf::Vector2f m = mousePosition();

    for (int i = 0; i < 3; i++) {
        sf::FloatRect r = optionRect(i);
        sf::RectangleShape item(r.size);
        item.setPosition(r.position);
        item.setFillColor(r.contains(m) ? kAccent : kSecondary);
        item.setOutlineThickness(1.f);
        item.setOutlineColor(kBorder);
        window.draw(item);

        drawLabel(levels[i], 18, r.position.x + 16.f, r.position.y + r.size.y / 2.f,
            r.contains(m) ? sf::Color::White : kText, i == difficulty);
    }
}

void GameUI::drawBoard() {
    const Board& board = game.getBoard();
    bool canClick = game.getState() == GameState::InProgress && game.currentPlayerIsHuman();
    sf::Vector2f m = mousePosition();

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            float left = kBoardX + c * kCell;
            float top = kBoardY + r * kCell;

            bool hover = canClick && !dropdownOpen && board.isCellEmpty(r, c)
                && sf::FloatRect({ left, top }, { kCell, kCell }).contains(m);

            sf::RectangleShape cell({ kCell - 8.f, kCell - 8.f });
            cell.setPosition({ left + 4.f, top + 4.f });
            cell.setFillColor(hover ? kCellHoverColor : kCellColor);
            cell.setOutlineThickness(1.f);
            cell.setOutlineColor(kBorder);
            window.draw(cell);

            drawMark(board.getMark(r, c), left + kCell / 2.f, top + kCell / 2.f);
        }
    }
}

void GameUI::drawMark(Mark mark, float cx, float cy) {
    if (mark == Mark::X) {
        for (float angle : { 45.f, -45.f }) {
            sf::RectangleShape bar({ 74.f, 12.f });
            bar.setOrigin({ 37.f, 6.f });
            bar.setPosition({ cx, cy });
            bar.setRotation(sf::degrees(angle));
            bar.setFillColor(kXColor);
            window.draw(bar);
        }
    }
    else if (mark == Mark::O) {
        sf::CircleShape circle(30.f);
        circle.setPointCount(64);
        circle.setOrigin({ 30.f, 30.f });
        circle.setPosition({ cx, cy });
        circle.setFillColor(sf::Color::Transparent);
        circle.setOutlineThickness(11.f);
        circle.setOutlineColor(kOColor);
        window.draw(circle);
    }
}

void GameUI::drawFooter() {
    drawCentered(statusText(), 26, 240.f, 678.f, statusColor(), true);
    drawCentered(scoreText(), 17, 240.f, 718.f, kMuted, false);
    drawButton(newRoundRect(), "New Round", kAccent, kAccentHover, sf::Color::White);
    drawButton(resetRect(), "Reset Score", kSecondary, kSecondaryHover, kText);
}

void GameUI::drawButton(const sf::FloatRect& rect, const std::string& label,
    sf::Color base, sf::Color hover, sf::Color textColor) {
    bool isHover = !dropdownOpen && rect.contains(mousePosition());
    sf::RectangleShape shape(rect.size);
    shape.setPosition(rect.position);
    shape.setFillColor(isHover ? hover : base);
    window.draw(shape);

    drawCentered(label, 19, rect.position.x + rect.size.x / 2.f,
        rect.position.y + rect.size.y / 2.f, textColor, true);
}

void GameUI::drawLabel(const std::string& str, unsigned size, float x, float cy,
    sf::Color color, bool bold) {
    if (!fontLoaded) return;
    sf::Text text(font, str, size);
    text.setFillColor(color);
    if (bold) text.setStyle(sf::Text::Bold);
    sf::FloatRect b = text.getLocalBounds();
    text.setPosition({ x - b.position.x, cy - (b.position.y + b.size.y / 2.f) });
    window.draw(text);
}

void GameUI::drawCentered(const std::string& str, unsigned size, float cx, float cy,
    sf::Color color, bool bold) {
    if (!fontLoaded) return;
    sf::Text text(font, str, size);
    text.setFillColor(color);
    if (bold) text.setStyle(sf::Text::Bold);
    sf::FloatRect b = text.getLocalBounds();
    text.setPosition({ cx - (b.position.x + b.size.x / 2.f),
                       cy - (b.position.y + b.size.y / 2.f) });
    window.draw(text);
}

std::string GameUI::statusText() const {
    switch (game.getState()) {
    case GameState::XWins:
        if (!vsComputer) return "X wins!";
        return humanIsX ? "You win!" : "Computer wins!";
    case GameState::OWins:
        if (!vsComputer) return "O wins!";
        return humanIsX ? "Computer wins!" : "You win!";
    case GameState::Draw:
        return "It's a draw!";
    default:
        if (vsComputer) {
            if (!game.currentPlayerIsHuman()) return "Computer is thinking...";
            return game.currentMark() == Mark::X ? "Your turn (X)" : "Your turn (O)";
        }
        return game.currentMark() == Mark::X ? "Player X's turn" : "Player O's turn";
    }
}

std::string GameUI::scoreText() const {
    std::string draws = "Draws: " + std::to_string(game.getDraws());
    if (vsComputer) {
        int you = humanIsX ? game.getScoreX() : game.getScoreO();
        int cpu = humanIsX ? game.getScoreO() : game.getScoreX();
        return "Score  -  You: " + std::to_string(you)
            + "   Computer: " + std::to_string(cpu) + "   " + draws;
    }
    return "Score  -  X: " + std::to_string(game.getScoreX())
        + "   O: " + std::to_string(game.getScoreO()) + "   " + draws;
}

sf::Color GameUI::statusColor() const {
    switch (game.getState()) {
    case GameState::XWins: return kXColor;
    case GameState::OWins: return kOColor;
    case GameState::Draw:  return kDrawColor;
    default:               return kText;
    }
}