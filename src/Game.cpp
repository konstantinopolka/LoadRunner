#include "Game.hpp"
#include <sstream>
#include <iomanip>

// Grid configuration (mirrors the original C# defaults)
static constexpr int GRID_H      = 10;
static constexpr int GRID_W      = 10;
static constexpr int MAX_STAIRS  = 10;
static constexpr int MAX_GOLD    =  5;
static constexpr int MAX_TELE    =  1;

// HUD panel width in pixels
static constexpr int HUD_W = 270;

// Window dimensions derived from grid + HUD
static constexpr int WIN_W = GRID_W * Cell::SIZE + HUD_W;
static constexpr int WIN_H = GRID_H * Cell::SIZE + 80;

// System font path (available on Ubuntu)
static constexpr const char* FONT_PATH =
    "/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf";

// Statistics file (written next to the executable)
static constexpr const char* STATS_FILE = "stats.txt";

// ---------------------------------------------------------------------------
// Construction
// ---------------------------------------------------------------------------

Game::Game()
    : m_window(sf::VideoMode(WIN_W, WIN_H), "LoadRunner",
               sf::Style::Titlebar | sf::Style::Close),
      m_stats(STATS_FILE)
{
    m_window.setFramerateLimit(60);

    if (!m_font.loadFromFile(FONT_PATH)) {
        // Fallback: try common alternative locations
        m_font.loadFromFile(
            "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf");
    }
}

// ---------------------------------------------------------------------------
// Main loop
// ---------------------------------------------------------------------------

void Game::run() {
    while (m_window.isOpen()) {
        handleEvents();
        render();
    }
}

// ---------------------------------------------------------------------------
// Event handling
// ---------------------------------------------------------------------------

void Game::handleEvents() {
    sf::Event event;
    while (m_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            m_window.close();

        if (event.type == sf::Event::KeyPressed) {
            switch (m_state) {

            case GameState::Menu:
                if (event.key.code == sf::Keyboard::Enter ||
                    event.key.code == sf::Keyboard::Space)
                    startNewGame();
                else if (event.key.code == sf::Keyboard::Escape)
                    m_window.close();
                break;

            case GameState::Playing:
                if (event.key.code == sf::Keyboard::Escape) {
                    m_state = GameState::Menu;
                    break;
                }
                {
                    GameEvent ev = m_engine->handleInput(event.key.code);
                    if (ev == GameEvent::Win)  endGame(true);
                    if (ev == GameEvent::Lose) endGame(false);
                }
                break;

            case GameState::GameOver:
                if (event.key.code == sf::Keyboard::Enter ||
                    event.key.code == sf::Keyboard::Space)
                    startNewGame();
                else if (event.key.code == sf::Keyboard::Escape)
                    m_state = GameState::Menu;
                break;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Rendering dispatch
// ---------------------------------------------------------------------------

void Game::render() {
    m_window.clear(sf::Color(240, 240, 240));

    switch (m_state) {
        case GameState::Menu:     drawMenu();     break;
        case GameState::Playing:  drawGame();     break;
        case GameState::GameOver: drawGameOver(); break;
    }

    m_window.display();
}

// ---------------------------------------------------------------------------
// Menu screen
// ---------------------------------------------------------------------------

void Game::drawMenu() {
    float cy = 60.f;
    drawCentred("LOADRUNNER", cy, 42, sf::Color(180, 0, 0)); cy += 60;
    drawCentred("C++ / SFML Port",  cy, 20); cy += 50;

    drawCentred("Press Enter or Space to start", cy, 18); cy += 30;
    drawCentred("Press Escape to quit",           cy, 18); cy += 60;

    // All-time statistics block
    const AllTimeStats& a = m_stats.allTime();
    if (a.totalGames > 0) {
        std::ostringstream ss;
        ss << "Games: " << a.totalGames
           << "   Wins: " << a.totalWins
           << "   Losses: " << a.totalLosses;
        drawCentred(ss.str(), cy, 16, sf::Color(60, 60, 60)); cy += 26;

        ss.str("");
        ss << "Best score: " << a.bestScore
           << "   Total gold: " << a.totalGoldEver;
        drawCentred(ss.str(), cy, 16, sf::Color(60, 60, 60));
    }
}

// ---------------------------------------------------------------------------
// In-game screen
// ---------------------------------------------------------------------------

void Game::drawGame() {
    m_engine->draw(m_window, m_font);
}

// ---------------------------------------------------------------------------
// Game-over screen (win or lose)
// ---------------------------------------------------------------------------

void Game::drawGameOver() {
    float cy = 40.f;

    if (m_lastWon) {
        drawCentred("YOU WIN!", cy, 40, sf::Color(0, 140, 0)); cy += 55;
    } else {
        drawCentred("GAME OVER", cy, 40, sf::Color(180, 0, 0)); cy += 55;
    }

    // Session summary
    auto fmtTime = [](double t) -> std::string {
        int m = static_cast<int>(t) / 60;
        int s = static_cast<int>(t) % 60;
        std::ostringstream ss;
        ss << std::setw(2) << std::setfill('0') << m << ":"
           << std::setw(2) << std::setfill('0') << s;
        return ss.str();
    };

    drawCentred("Gold collected : " + std::to_string(m_lastSession.goldCollected) +
                " / " + std::to_string(m_lastSession.goldTarget), cy, 18); cy += 26;
    drawCentred("Steps taken    : " + std::to_string(m_lastSession.stepsTotal),    cy, 18); cy += 26;
    drawCentred("Teleports used : " + std::to_string(m_lastSession.teleportsUsed), cy, 18); cy += 26;
    drawCentred("Time           : " + fmtTime(m_lastSession.timeSec),              cy, 18); cy += 50;

    // All-time stats
    const AllTimeStats& a = m_stats.allTime();
    drawCentred("=== All-Time Stats ===",                         cy, 18); cy += 28;

    std::ostringstream ss;
    ss << "Games: " << a.totalGames
       << "  Wins: " << a.totalWins
       << "  Losses: " << a.totalLosses;
    drawCentred(ss.str(), cy, 16, sf::Color(60, 60, 60)); cy += 24;

    ss.str("");
    ss << "Best score: " << a.bestScore << "  Total gold: " << a.totalGoldEver;
    drawCentred(ss.str(), cy, 16, sf::Color(60, 60, 60)); cy += 24;

    if (a.bestWinTime > 0.0) {
        drawCentred("Best win time: " + fmtTime(a.bestWinTime), cy, 16, sf::Color(60, 60, 60));
        cy += 24;
    }

    cy += 20;
    drawCentred("Enter/Space - new game   |   Esc - menu", cy, 16);
}

// ---------------------------------------------------------------------------
// State transitions
// ---------------------------------------------------------------------------

void Game::startNewGame() {
    m_engine = std::make_unique<Engine>(
        GRID_H, GRID_W, MAX_STAIRS, MAX_GOLD, MAX_TELE);
    m_state = GameState::Playing;
}

void Game::endGame(bool won) {
    m_lastWon = won;

    // Capture session stats from the engine
    if (m_engine) {
        m_lastSession.goldCollected  = m_engine->points();
        m_lastSession.goldTarget     = m_engine->goldTarget();
        m_lastSession.stepsTotal     = m_engine->stepCount();
        m_lastSession.teleportsUsed  = m_engine->teleportsConsumed();
        m_lastSession.timeSec        = m_engine->elapsedSeconds();
        m_lastSession.won            = won;
    }

    m_stats.recordSession(m_lastSession);
    m_state = GameState::GameOver;
}

// ---------------------------------------------------------------------------
// Utility
// ---------------------------------------------------------------------------

void Game::drawCentred(const std::string& text, float y, unsigned size,
                       sf::Color colour)
{
    sf::Text t;
    t.setFont(m_font);
    t.setString(text);
    t.setCharacterSize(size);
    t.setFillColor(colour);
    sf::FloatRect bounds = t.getLocalBounds();
    t.setPosition(
        (static_cast<float>(WIN_W) - bounds.width) / 2.f - bounds.left,
        y
    );
    m_window.draw(t);
}
