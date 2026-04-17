#include "Engine.hpp"
#include <sstream>
#include <iomanip>

Engine::Engine(int height, int width, int maxStairs, int maxGoldBars, int teleports)
    : m_area(height, width, maxStairs, maxGoldBars, teleports)
{
    m_lastAction = "Use WASD to move  |  Z/X to dig pits  |  Space to teleport";
}

// ---------------------------------------------------------------------------
// Timer helpers
// ---------------------------------------------------------------------------

double Engine::elapsedSeconds() const {
    if (!m_timerRunning) return 0.0;
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(now - m_startTime).count();
}

// ---------------------------------------------------------------------------
// Input
// ---------------------------------------------------------------------------

Engine::Delta Engine::moveDelta(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::W: return { -1,  0 };
        case sf::Keyboard::S: return {  1,  0 };
        case sf::Keyboard::D: return {  0,  1 };
        case sf::Keyboard::A: return {  0, -1 };
        default:              return {  0,  0 };
    }
}

GameEvent Engine::handleInput(sf::Keyboard::Key key) {
    // Start the session timer on first input
    if (!m_timerRunning) {
        m_startTime   = std::chrono::steady_clock::now();
        m_timerRunning = true;
    }

    if (key == sf::Keyboard::W || key == sf::Keyboard::A ||
        key == sf::Keyboard::S || key == sf::Keyboard::D)
    {
        auto [dr, dc] = moveDelta(key);
        doMove(dr, dc);
        applyGravity();
    }
    else if (key == sf::Keyboard::Z) {
        doPit(1, -1);    // dig below-left
        applyGravity();
    }
    else if (key == sf::Keyboard::X) {
        doPit(1,  1);    // dig below-right
        applyGravity();
    }
    else if (key == sf::Keyboard::Space) {
        if (m_teleports > 0) {
            doTeleport();
            applyGravity();
            m_lastAction = "Teleported!";
        } else {
            m_lastAction = "No teleports left";
        }
    }

    // --- Win / Lose checks ---
    if (m_points >= m_area.userGoldBars)
        return GameEvent::Win;
    if (m_area.playerRow >= m_area.height() - 1)
        return GameEvent::Lose;

    return GameEvent::None;
}

// ---------------------------------------------------------------------------
// Movement
// ---------------------------------------------------------------------------

bool Engine::canMove(int r, int c) const {
    return m_area.at(r, c).isPassable();
}

bool Engine::canDig(int r, int c) const {
    // Cannot dig boundary columns; can only dig into a Wall
    if (c <= 0 || c >= m_area.width() - 1) return false;
    return m_area.at(r, c).type == CellType::Wall;
}

void Engine::checkPickup(int r, int c) {
    CellType t = m_area.at(r, c).type;
    if (t == CellType::GoldBar) {
        ++m_points;
        m_lastAction = "Collected a gold bar! (" + std::to_string(m_points) +
                       "/" + std::to_string(m_area.userGoldBars) + ")";
    } else if (t == CellType::Teleport) {
        ++m_teleports;
        m_lastAction = "Picked up a teleport! (" + std::to_string(m_teleports) + " total)";
    }
}

void Engine::doMove(int dr, int dc) {
    int nr = m_area.playerRow + dr;
    int nc = m_area.playerCol + dc;

    if (!canMove(nr, nc)) {
        m_lastAction = "Blocked!";
        return;
    }

    // Restore the cell under the player
    CellType prevUnder = m_cellUnderPlayer;
    m_area.at(m_area.playerRow, m_area.playerCol) =
        Cell(prevUnder, m_area.playerRow, m_area.playerCol);

    // Check pickup before placing Player
    checkPickup(nr, nc);

    m_cellUnderPlayer = m_area.at(nr, nc).type;
    if (m_cellUnderPlayer == CellType::GoldBar ||
        m_cellUnderPlayer == CellType::Teleport)
        m_cellUnderPlayer = CellType::Empty; // consumed

    m_area.playerRow = nr;
    m_area.playerCol = nc;
    m_area.at(nr, nc) = Cell(CellType::Player, nr, nc);
    ++m_area.stepCount;

    // Close the old pit (if any) once the player makes a successful move
    if (m_pitActive) {
        m_area.at(m_pitRow, m_pitCol) = Cell(CellType::Wall, m_pitRow, m_pitCol);
        m_pitActive = false;
    }

    if (m_lastAction == "Blocked!" || m_lastAction.rfind("No teleports", 0) == 0)
        m_lastAction = "Moved";
}

void Engine::applyGravity() {
    // Player falls while the cell below is passable, not a stair, and within bounds
    while (true) {
        int below = m_area.playerRow + 1;
        if (below >= m_area.height()) break;
        if (!m_area.at(below, m_area.playerCol).isPassable()) break;
        if (m_area.at(below, m_area.playerCol).type == CellType::Stair) break;
        if (m_cellUnderPlayer == CellType::Stair) break;

        // Restore cell under player
        m_area.at(m_area.playerRow, m_area.playerCol) =
            Cell(m_cellUnderPlayer, m_area.playerRow, m_area.playerCol);

        checkPickup(below, m_area.playerCol);
        m_cellUnderPlayer = m_area.at(below, m_area.playerCol).type;
        if (m_cellUnderPlayer == CellType::GoldBar ||
            m_cellUnderPlayer == CellType::Teleport)
            m_cellUnderPlayer = CellType::Empty;

        m_area.playerRow = below;
        m_area.at(below, m_area.playerCol) = Cell(CellType::Player, below, m_area.playerCol);
    }
}

void Engine::doPit(int dr, int dc) {
    int tr = m_area.playerRow + dr;
    int tc = m_area.playerCol + dc;

    if (!canDig(tr, tc)) {
        m_lastAction = "Cannot dig there";
        return;
    }

    // Close previous pit if still open
    if (m_pitActive)
        m_area.at(m_pitRow, m_pitCol) = Cell(CellType::Wall, m_pitRow, m_pitCol);

    m_area.at(tr, tc) = Cell(CellType::Empty, tr, tc);
    m_pitActive = true;
    m_pitRow = tr;
    m_pitCol = tc;
    ++m_area.stepCount;
    m_lastAction = "Dug a pit";
}

void Engine::doTeleport() {
    // Restore cell under player
    m_area.at(m_area.playerRow, m_area.playerCol) =
        Cell(m_cellUnderPlayer, m_area.playerRow, m_area.playerCol);

    // Find a random passable cell
    std::uniform_int_distribution<int> rDist(0, m_area.height() - 2);
    std::uniform_int_distribution<int> cDist(1, m_area.width()  - 2);
    std::mt19937 rng(std::random_device{}());

    for (int tries = 0; tries < 10000; ++tries) {
        int nr = rDist(rng);
        int nc = cDist(rng);
        if (m_area.at(nr, nc).isPassable() &&
            m_area.at(nr, nc).type != CellType::Player)
        {
            checkPickup(nr, nc);
            m_cellUnderPlayer = m_area.at(nr, nc).type;
            if (m_cellUnderPlayer == CellType::GoldBar ||
                m_cellUnderPlayer == CellType::Teleport)
                m_cellUnderPlayer = CellType::Empty;

            m_area.playerRow = nr;
            m_area.playerCol = nc;
            m_area.at(nr, nc) = Cell(CellType::Player, nr, nc);
            --m_teleports;
            ++m_teleportsConsumed;
            return;
        }
    }
}

// ---------------------------------------------------------------------------
// Rendering
// ---------------------------------------------------------------------------

void Engine::draw(sf::RenderWindow& window, const sf::Font& font) const {
    m_area.draw(window);
    drawHUD(window, font);
}

void Engine::drawHUD(sf::RenderWindow& window, const sf::Font& font) const {
    // HUD panel placed to the right of the grid
    int panelX = m_area.width() * Cell::SIZE + 10;

    auto makeText = [&](const std::string& s, float y) {
        sf::Text t;
        t.setFont(font);
        t.setString(s);
        t.setCharacterSize(16);
        t.setFillColor(sf::Color::Black);
        t.setPosition(static_cast<float>(panelX), y);
        window.draw(t);
    };

    // Format elapsed time as mm:ss
    double elapsed = elapsedSeconds();
    int minutes = static_cast<int>(elapsed) / 60;
    int seconds = static_cast<int>(elapsed) % 60;
    std::ostringstream timeStr;
    timeStr << std::setw(2) << std::setfill('0') << minutes << ":"
            << std::setw(2) << std::setfill('0') << seconds;

    float y = 10.f;
    makeText("=== LoadRunner ===",               y); y += 28;
    makeText("Gold:  " + std::to_string(m_points) +
             " / " + std::to_string(m_area.userGoldBars), y); y += 24;
    makeText("Teleports: " + std::to_string(m_teleports), y); y += 24;
    makeText("Steps: " + std::to_string(m_area.stepCount), y); y += 24;
    makeText("Time:  " + timeStr.str(),           y); y += 40;
    makeText("Controls:",                          y); y += 22;
    makeText("WASD   - move",                      y); y += 20;
    makeText("Z/X    - dig pit",                   y); y += 20;
    makeText("Space  - teleport",                  y); y += 20;
    makeText("Esc    - menu",                      y); y += 36;
    makeText(m_lastAction,                         y);
}
