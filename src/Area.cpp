#include "Area.hpp"
#include <stdexcept>

Area::Area(int height, int width, int stairs, int goldBars, int teleports)
    : m_height(height), m_width(width),
      m_cells(height, std::vector<Cell>(width)),
      m_boundary(CellType::Wall, -1, -1)
{
    // Seed RNG with a non-deterministic value
    std::random_device rd;
    m_rng.seed(rd());

    // Clamp counts to sensible maximums (mirrors C# clamping)
    int maxStairs   = (width - 2) * (height / 2 - 1);
    int maxGoldBars = (width - 2) * (height / 2);
    int maxTeleports = 1;

    if (goldBars  > maxGoldBars)  goldBars  = maxGoldBars;
    if (stairs    > maxStairs)    stairs    = maxStairs;
    if (teleports > maxTeleports) teleports = maxTeleports;

    userGoldBars   = goldBars;
    m_userStairs   = stairs;
    m_userTeleports = teleports;

    fill();
}

Cell& Area::at(int r, int c) {
    if (r < 0 || r >= m_height || c < 0 || c >= m_width) return m_boundary;
    return m_cells[r][c];
}

const Cell& Area::at(int r, int c) const {
    if (r < 0 || r >= m_height || c < 0 || c >= m_width) return m_boundary;
    return m_cells[r][c];
}

void Area::draw(sf::RenderWindow& window) const {
    for (int r = 0; r < m_height; ++r)
        for (int c = 0; c < m_width; ++c)
            m_cells[r][c].draw(window);
}

void Area::fill() {
    fillEmpties();
    fillWalls();
    fillStairs();
    fillPlayer();
    fillGoldBars();
    fillTeleports();
}

void Area::fillEmpties() {
    for (int r = 0; r < m_height; ++r)
        for (int c = 0; c < m_width; ++c)
            m_cells[r][c] = Cell(CellType::Empty, r, c);
}

void Area::fillWalls() {
    // Alternating horizontal wall rows, matching the original C# logic:
    // if height is even, first wall row is 1; if odd, it is 0.
    int firstWallRow = (m_height % 2 == 0) ? 1 : 0;
    for (int r = firstWallRow; r < m_height; r += 2)
        for (int c = 0; c < m_width; ++c)
            m_cells[r][c] = Cell(CellType::Wall, r, c);

    // Left and right boundary columns are always walls
    for (int r = 0; r < m_height; ++r) {
        m_cells[r][0]           = Cell(CellType::Wall, r, 0);
        m_cells[r][m_width - 1] = Cell(CellType::Wall, r, m_width - 1);
    }
}

void Area::makeStair(int& count, int c, int r) {
    if (m_cells[r][c].type == CellType::Wall) {
        m_cells[r][c] = Cell(CellType::Stair, r, c);
        ++count;
        // The empty cell directly below a wall-stair also becomes a stair
        if (r + 1 < m_height && m_cells[r + 1][c].type == CellType::Empty) {
            m_cells[r + 1][c] = Cell(CellType::Stair, r + 1, c);
            ++count;
        }
    }
}

void Area::fillStairs() {
    std::uniform_int_distribution<int> colDist(1, m_width - 2);
    int count = 0;

    // First pass: try one stair per interior row
    for (int r = 1; r < m_height - 1; ++r) {
        int c = colDist(m_rng);
        makeStair(count, c, r);
    }
    // Second pass: keep trying until we reach the target
    std::uniform_int_distribution<int> rowDist(1, m_height - 2);
    while (count < m_userStairs) {
        int c = colDist(m_rng);
        int r = rowDist(m_rng);
        makeStair(count, c, r);
    }
}

void Area::fillPlayer() {
    std::uniform_int_distribution<int> rowDist(0, m_height - 3);
    std::uniform_int_distribution<int> colDist(1, m_width - 2);
    while (true) {
        int r = rowDist(m_rng);
        int c = colDist(m_rng);
        if (m_cells[r][c].type == CellType::Empty) {
            m_cells[r][c] = Cell(CellType::Player, r, c);
            playerRow = r;
            playerCol = c;
            return;
        }
    }
}

void Area::fillPassableCells(int count, CellType type) {
    std::uniform_int_distribution<int> colDist(1, m_width - 2);
    std::uniform_int_distribution<int> rowDist(0, m_height - 2);
    int placed = 0;
    while (placed < count) {
        int c = colDist(m_rng);
        int r = rowDist(m_rng);
        if (m_cells[r][c].type == CellType::Empty) {
            m_cells[r][c] = Cell(type, r, c);
            ++placed;
        }
    }
}

void Area::fillGoldBars()  { fillPassableCells(userGoldBars,   CellType::GoldBar);  }
void Area::fillTeleports() { fillPassableCells(m_userTeleports, CellType::Teleport); }
