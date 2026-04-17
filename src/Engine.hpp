#pragma once
#include "Area.hpp"
#include <chrono>
#include <string>

// Describes the outcome of one HandleInput call
enum class GameEvent {
    None,
    Win,
    Lose
};

class Engine {
public:
    Engine(int height = 10, int width = 10, int maxStairs = 4,
           int maxGoldBars = 5, int teleports = 1);

    // Process one key press; returns Win/Lose when the game ends
    GameEvent handleInput(sf::Keyboard::Key key);

    // Draw the grid + HUD stats panel
    void draw(sf::RenderWindow& window, const sf::Font& font) const;

    // --- Statistics accessors (used by Stats system, Phase 5) ---
    int  points()          const { return m_points; }
    int  teleportsLeft()   const { return m_teleports; }
    int  stepCount()       const { return m_area.stepCount; }
    int  goldTarget()          const { return m_area.userGoldBars; }
    int  teleportsConsumed()   const { return m_teleportsConsumed; }
    double elapsedSeconds() const;

    // Grid dimensions (needed to size the window)
    int areaHeight() const { return m_area.height(); }
    int areaWidth()  const { return m_area.width();  }

    // Last action text (shown in HUD)
    std::string lastActionText() const { return m_lastAction; }

private:
    Area m_area;
    int  m_points              = 0;
    int  m_teleports           = 0;
    int  m_teleportsConsumed   = 0;

    CellType m_cellUnderPlayer = CellType::Empty; // cell that was under player before they moved onto it

    // Pending pit management
    bool m_pitActive = false;
    int  m_pitRow = 0, m_pitCol = 0;

    std::string m_lastAction;

    // Session timer
    std::chrono::steady_clock::time_point m_startTime;
    bool m_timerRunning = false;

    // Movement deltas: {dRow, dCol}
    struct Delta { int dr, dc; };
    static Delta moveDelta(sf::Keyboard::Key key);

    // Helpers
    void applyGravity();
    void checkPickup(int r, int c);
    void doTeleport();
    void doMove(int dr, int dc);
    void doPit(int dr, int dc);
    bool canMove(int r, int c) const;
    bool canDig(int r, int c) const;

    void drawHUD(sf::RenderWindow& window, const sf::Font& font) const;
};
