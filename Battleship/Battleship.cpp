#include <SFML/Graphics.hpp>
#include <array>
#include <optional>
#include <string>
#include <sstream>
#include "Player.h"

namespace
{
    constexpr unsigned int WINDOW_WIDTH = 1280;
    constexpr unsigned int WINDOW_HEIGHT = 820;
    constexpr float CELL_SIZE = 36.f;
    constexpr float BOARD_SIZE = CELL_SIZE * 10.f;
    constexpr float LEFT_BOARD_X = 72.f;
    constexpr float RIGHT_BOARD_X = 808.f;
    constexpr float BOARD_Y = 270.f;

    const sf::Color BACKGROUND(10, 18, 32);
    const sf::Color PANEL(19, 31, 50);
    const sf::Color GRID_CELL(28, 48, 70);
    const sf::Color GRID_LINE(62, 91, 119);
    const sf::Color TEXT(230, 239, 248);
    const sf::Color MUTED(145, 166, 188);
    const sf::Color SHIP_COLOR(38, 166, 151);
    const sf::Color HIT_COLOR(218, 73, 82);
    const sf::Color MISS_COLOR(115, 177, 207);
    const sf::Color ACCENT(53, 139, 220);

    enum class GamePhase
    {
        PlayerOnePlacement,
        PlayerTwoPlacement,
        Playing,
        GameOver
    };

    const std::array<std::string, 5> SHIP_NAMES = {
        "Warrior", "Warrior", "Destroyer", "Destroyer", "Tank"
    };

    const std::array<int, 5> SHIP_SIZES = { 3, 3, 4, 4, 5 };

    void drawText(sf::RenderWindow& window, const sf::Font& font,
                  const std::string& value, float x, float y,
                  unsigned int size, sf::Color color = TEXT)
    {
        sf::Text text(font, value, size);
        text.setFillColor(color);
        text.setPosition({ x, y });
        window.draw(text);
    }

    bool inside(float x, float y, float left, float top, float width, float height)
    {
        return x >= left && x <= left + width &&
               y >= top && y <= top + height;
    }

    bool cellFromMouse(float mouseX, float mouseY, float boardX,
                       int& row, int& column)
    {
        if (!inside(mouseX, mouseY, boardX, BOARD_Y, BOARD_SIZE, BOARD_SIZE))
            return false;

        column = static_cast<int>((mouseX - boardX) / CELL_SIZE);
        row = static_cast<int>((mouseY - BOARD_Y) / CELL_SIZE);
        return row >= 0 && row < 10 && column >= 0 && column < 10;
    }

    void drawBoard(sf::RenderWindow& window, const sf::Font& font,
                   const Player& player, float x, const std::string& title,
                   const std::string& subtitle, bool revealShips,
                   bool active)
    {
        sf::RectangleShape panel({ BOARD_SIZE + 34.f, BOARD_SIZE + 100.f });
        panel.setPosition({ x - 17.f, BOARD_Y - 66.f });
        panel.setFillColor(PANEL);
        panel.setOutlineThickness(active ? 2.f : 1.f);
        panel.setOutlineColor(active ? ACCENT : sf::Color(42, 62, 83));
        window.draw(panel);

        drawText(window, font, title, x, BOARD_Y - 55.f, 22, TEXT);
        drawText(window, font, subtitle, x, BOARD_Y - 27.f, 13, MUTED);

        for (int row = 0; row < 10; row++) {
            drawText(window, font, std::to_string(row),
                     x - 20.f, BOARD_Y + row * CELL_SIZE + 8.f, 12, MUTED);

            for (int column = 0; column < 10; column++) {
                const float cellX = x + column * CELL_SIZE;
                const float cellY = BOARD_Y + row * CELL_SIZE;
                const int value = player.boardCellAt(row, column);

                sf::RectangleShape cell({ CELL_SIZE - 2.f, CELL_SIZE - 2.f });
                cell.setPosition({ cellX + 1.f, cellY + 1.f });
                cell.setFillColor(GRID_CELL);
                cell.setOutlineThickness(1.f);
                cell.setOutlineColor(GRID_LINE);

                if (revealShips && value > 0)
                    cell.setFillColor(SHIP_COLOR);
                else if (value == Board::MISS_CELL)
                    cell.setFillColor(MISS_COLOR);
                else if (value < 0)
                    cell.setFillColor(HIT_COLOR);

                window.draw(cell);

                if (value == Board::MISS_CELL) {
                    sf::CircleShape dot(4.f);
                    dot.setFillColor(sf::Color(225, 242, 250));
                    dot.setPosition({ cellX + CELL_SIZE / 2.f - 4.f,
                                      cellY + CELL_SIZE / 2.f - 4.f });
                    window.draw(dot);
                }
                else if (value < 0 && value != Board::MISS_CELL) {
                    sf::CircleShape mark(5.f);
                    mark.setFillColor(sf::Color(255, 235, 235));
                    mark.setPosition({ cellX + CELL_SIZE / 2.f - 5.f,
                                       cellY + CELL_SIZE / 2.f - 5.f });
                    window.draw(mark);
                }
            }
        }

        for (int column = 0; column < 10; column++) {
            drawText(window, font, std::to_string(column),
                     x + column * CELL_SIZE + 12.f, BOARD_Y - 18.f, 11, MUTED);
        }
    }

    void drawButton(sf::RenderWindow& window, const sf::Font& font,
                    float x, float y, float width, float height,
                    const std::string& label, bool selected = false)
    {
        sf::RectangleShape button({ width, height });
        button.setPosition({ x, y });
        button.setFillColor(selected ? ACCENT : sf::Color(35, 57, 80));
        button.setOutlineThickness(1.f);
        button.setOutlineColor(selected ? sf::Color(112, 184, 245) : GRID_LINE);
        window.draw(button);

        sf::Text text(font, label, 15);
        text.setFillColor(TEXT);
        const sf::FloatRect bounds = text.getLocalBounds();
        text.setPosition({ x + (width - bounds.size.x) / 2.f,
                           y + (height - bounds.size.y) / 2.f - 4.f });
        window.draw(text);
    }
}

int main()
{
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf") &&
        !font.openFromFile("C:/Windows/Fonts/segoeui.ttf")) {
        return 1;
    }

    Player playerOne("Player 1");
    Player playerTwo("Player 2");
    playerOne.createFleet();
    playerTwo.createFleet();

    GamePhase phase = GamePhase::PlayerOnePlacement;
    int shipIndex = 0;
    int currentPlayer = 1;
    char orientation = 'H';
    int scoreOne = 0;
    int scoreTwo = 0;
    std::string status = "Player 1: place your first ship. Player 2, look away.";
    std::string winner;

    sf::RenderWindow window(
        sf::VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }),
        "BATTLESHIP  |  LOCAL MULTIPLAYER"
    );
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
                else if (key->code == sf::Keyboard::Key::R &&
                         (phase == GamePhase::PlayerOnePlacement ||
                          phase == GamePhase::PlayerTwoPlacement)) {
                    orientation = (orientation == 'H') ? 'V' : 'H';
                }
                else if (phase == GamePhase::GameOver &&
                         key->code == sf::Keyboard::Key::Enter) {
                    window.close();
                }
            }

            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button != sf::Mouse::Button::Left)
                    continue;

                const float mouseX = static_cast<float>(mouse->position.x);
                const float mouseY = static_cast<float>(mouse->position.y);

                if ((phase == GamePhase::PlayerOnePlacement ||
                     phase == GamePhase::PlayerTwoPlacement) &&
                    inside(mouseX, mouseY, 500.f, 715.f, 280.f, 48.f)) {
                    orientation = (orientation == 'H') ? 'V' : 'H';
                    continue;
                }

                if (phase == GamePhase::PlayerOnePlacement ||
                    phase == GamePhase::PlayerTwoPlacement) {
                    const bool placingPlayerOne =
                        phase == GamePhase::PlayerOnePlacement;
                    const float boardX = placingPlayerOne ? LEFT_BOARD_X : RIGHT_BOARD_X;

                    int row = 0;
                    int column = 0;
                    if (!cellFromMouse(mouseX, mouseY, boardX, row, column))
                        continue;

                    Player& placingPlayer = placingPlayerOne ? playerOne : playerTwo;

                    if (placingPlayer.placeShipAt(shipIndex, row, column, orientation)) {
                        shipIndex++;

                        if (shipIndex == 5) {
                            shipIndex = 0;
                            orientation = 'H';

                            if (placingPlayerOne) {
                                phase = GamePhase::PlayerTwoPlacement;
                                status = "Player 1 is done. Player 2, place your fleet now. Player 1, look away.";
                            }
                            else {
                                phase = GamePhase::Playing;
                                currentPlayer = 1;
                                status = "Both fleets are hidden. Player 1, choose a cell on Player 2's board.";
                            }
                        }
                        else {
                            status = (placingPlayerOne ? "Player 1" : "Player 2") +
                                std::string(": placed ") + SHIP_NAMES[shipIndex - 1] +
                                ". Now place " + SHIP_NAMES[shipIndex] +
                                " (size " + std::to_string(SHIP_SIZES[shipIndex]) + ").";
                        }
                    }
                    else {
                        status = "That placement is invalid or overlaps another ship. Choose another cell.";
                    }
                }
                else if (phase == GamePhase::Playing) {
                    const bool playerOneTurn = currentPlayer == 1;
                    const float targetX = playerOneTurn ? RIGHT_BOARD_X : LEFT_BOARD_X;

                    int row = 0;
                    int column = 0;
                    if (!cellFromMouse(mouseX, mouseY, targetX, row, column))
                        continue;

                    Player& target = playerOneTurn ? playerTwo : playerOne;
                    Player& attacker = playerOneTurn ? playerOne : playerTwo;

                    if (!target.isValidAttack(row, column)) {
                        status = "That cell has already been attacked. Choose another one.";
                        continue;
                    }

                    const int previousValue = target.boardCellAt(row, column);
                    Ship* sunkShip = target.receiveAttack(row, column);

                    if (previousValue == 0) {
                        status = (playerOneTurn ? "Player 1" : "Player 2");
                        status += " missed. Turn passed to the other player.";
                    }
                    else {
                        status = (playerOneTurn ? "Player 1" : "Player 2");
                        status += " scored a hit!";

                        if (sunkShip != nullptr) {
                            const int newScore = attacker.awardPoints(sunkShip);
                            if (playerOneTurn)
                                scoreOne = newScore;
                            else
                                scoreTwo = newScore;

                            status = (playerOneTurn ? "Player 1" : "Player 2") +
                                std::string(" sank a ") + sunkShip->name +
                                " and earned " + std::to_string(sunkShip->calculatePoints()) +
                                " points!";
                        }
                    }

                    if (target.hasLost()) {
                        phase = GamePhase::GameOver;
                        winner = playerOneTurn ? "PLAYER 1 WINS!" : "PLAYER 2 WINS!";
                        status = winner;
                    }
                    else {
                        currentPlayer = (currentPlayer == 1) ? 2 : 1;
                    }
                }
            }
        }

        window.clear(BACKGROUND);

        drawText(window, font, "BATTLESHIP", 72.f, 35.f, 34, TEXT);
        drawText(window, font, "LOCAL MULTIPLAYER  /  TWO FLEETS  /  ONE WINNER",
                 75.f, 80.f, 13, MUTED);

        sf::RectangleShape statusPanel({ 1136.f, 72.f });
        statusPanel.setPosition({ 72.f, 130.f });
        statusPanel.setFillColor(PANEL);
        statusPanel.setOutlineThickness(1.f);
        statusPanel.setOutlineColor(GRID_LINE);
        window.draw(statusPanel);
        drawText(window, font, status, 92.f, 151.f, 16, TEXT);

        std::string leftSubtitle;
        std::string rightSubtitle;
        bool revealLeft = false;
        bool revealRight = false;
        bool leftActive = false;
        bool rightActive = false;

        if (phase == GamePhase::PlayerOnePlacement) {
            leftSubtitle = "SHIP PLACEMENT  /  SHIPS VISIBLE";
            rightSubtitle = "PLAYER 2  /  WAITING";
            revealLeft = true;
            leftActive = true;
        }
        else if (phase == GamePhase::PlayerTwoPlacement) {
            leftSubtitle = "PLAYER 1  /  FLEET HIDDEN";
            rightSubtitle = "SHIP PLACEMENT  /  SHIPS VISIBLE";
            revealRight = true;
            rightActive = true;
        }
        else {
            leftSubtitle = "PLAYER 1  /  " + std::to_string(scoreOne) + " POINTS";
            rightSubtitle = "PLAYER 2  /  " + std::to_string(scoreTwo) + " POINTS";
            leftActive = phase == GamePhase::Playing && currentPlayer == 2;
            rightActive = phase == GamePhase::Playing && currentPlayer == 1;
        }

        drawBoard(window, font, playerOne, LEFT_BOARD_X, "PLAYER 1",
                  leftSubtitle, revealLeft, leftActive);
        drawBoard(window, font, playerTwo, RIGHT_BOARD_X, "PLAYER 2",
                  rightSubtitle, revealRight, rightActive);

        if (phase == GamePhase::PlayerOnePlacement ||
            phase == GamePhase::PlayerTwoPlacement) {
            const std::string currentShip = SHIP_NAMES[shipIndex] +
                "  /  SIZE " + std::to_string(SHIP_SIZES[shipIndex]);
            drawText(window, font, "NEXT SHIP: " + currentShip,
                     72.f, 680.f, 17, TEXT);
            drawText(window, font, "Click a starting cell. Press R or use the button to rotate.",
                     72.f, 706.f, 13, MUTED);
            drawButton(window, font, 500.f, 715.f, 280.f, 48.f,
                       orientation == 'H' ? "ORIENTATION: HORIZONTAL" :
                                            "ORIENTATION: VERTICAL",
                       true);
        }
        else if (phase == GamePhase::Playing) {
            drawText(window, font,
                     currentPlayer == 1 ? "PLAYER 1'S TURN" : "PLAYER 2'S TURN",
                     72.f, 690.f, 18, ACCENT);
            drawText(window, font,
                     currentPlayer == 1 ? "Click a cell on Player 2's board." :
                                          "Click a cell on Player 1's board.",
                     72.f, 720.f, 14, MUTED);
            drawText(window, font, "HIT", 890.f, 690.f, 13, HIT_COLOR);
            drawText(window, font, "MISS", 970.f, 690.f, 13, MISS_COLOR);
        }
        else if (phase == GamePhase::GameOver) {
            sf::RectangleShape overlay({ 650.f, 150.f });
            overlay.setPosition({ 315.f, 330.f });
            overlay.setFillColor(sf::Color(12, 24, 40, 245));
            overlay.setOutlineThickness(2.f);
            overlay.setOutlineColor(ACCENT);
            window.draw(overlay);

            drawText(window, font, winner, 500.f, 360.f, 34, ACCENT);
            drawText(window, font,
                     "Player 1: " + std::to_string(scoreOne) +
                     " points     Player 2: " + std::to_string(scoreTwo) + " points",
                     405.f, 415.f, 17, TEXT);
            drawText(window, font, "Press ENTER to close the game.",
                     485.f, 455.f, 14, MUTED);
        }

        drawText(window, font, "ESC  /  QUIT", 1080.f, 780.f, 12, MUTED);
        window.display();
    }

    return 0;
}
