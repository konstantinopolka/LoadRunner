#pragma once
#include "Engine.hpp"
#include "Stats.hpp"
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>

enum class GameState {
    Menu,
    Playing,
    GameOver   // covers both Win and Lose
};

class Game {
public:
    Game();
    void run();

private:
    sf::RenderWindow m_window;
    sf::Font         m_font;
    GameState        m_state = GameState::Menu;

    std::unique_ptr<Engine> m_engine;
    Stats                   m_stats;

    // End-of-game info
    bool        m_lastWon     = false;
    SessionStats m_lastSession;

    void handleEvents();
    void update();
    void render();

    void startNewGame();
    void endGame(bool won);

    void drawMenu();
    void drawGame();
    void drawGameOver();

    // Helper: draw centred text
    void drawCentred(const std::string& text, float y, unsigned size,
                     sf::Color colour = sf::Color::Black);
};
