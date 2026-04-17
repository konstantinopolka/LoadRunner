#pragma once
#include "Cell.hpp"
#include <vector>
#include <random>
#include <functional>

class Area {
public:
    // Construct the game area; dimensions and counts mirror the original C# game
    Area(int height = 10, int width = 10, int stairs = 4,
         int goldBars = 5, int teleports = 1);

    // Grid dimensions
    int height() const { return m_height; }
    int width()  const { return m_width; }

    // Player position (row, col)
    int playerRow = 0;
    int playerCol = 0;

    // How many gold bars the player must collect to win
    int userGoldBars = 0;

    // Total steps taken this session
    int stepCount = 0;

    // Read/write access to a cell (returns a Wall for out-of-bounds)
    Cell& at(int r, int c);
    const Cell& at(int r, int c) const;

    // Draw every cell to the window
    void draw(sf::RenderWindow& window) const;

private:
    int m_height, m_width;
    int m_userStairs, m_userTeleports;

    std::vector<std::vector<Cell>> m_cells;
    Cell m_boundary; // returned for out-of-bounds reads

    std::mt19937 m_rng;

    void fill();
    void fillEmpties();
    void fillWalls();
    void fillStairs();
    void fillPlayer();
    void fillGoldBars();
    void fillTeleports();

    // Try to turn the Wall at (r,c) into a Stair; increments count on success
    void makeStair(int& count, int c, int r);

    // Place 'count' cells of 'type' at random Empty positions
    void fillPassableCells(int count, CellType type);
};
