#pragma once
#include <SFML/Graphics.hpp>
#include <string>

enum class CellType {
    Empty,
    Wall,
    Player,
    Stair,
    GoldBar,
    Teleport
};

// Returns whether the given cell type is passable (player can occupy it)
inline bool cellIsPassable(CellType t) {
    return t != CellType::Wall;
}

// Returns the display colour for the cell type
inline sf::Color cellColor(CellType t) {
    switch (t) {
        case CellType::Wall:     return sf::Color::Black;
        case CellType::Player:   return sf::Color::Red;
        case CellType::Stair:    return sf::Color(244, 164, 96);  // SandyBrown
        case CellType::GoldBar:  return sf::Color::Yellow;
        case CellType::Teleport: return sf::Color::Blue;
        default:                 return sf::Color(211, 211, 211); // LightGray
    }
}

// Returns a short log comment when the player steps onto this cell type
inline std::string cellComment(CellType t) {
    switch (t) {
        case CellType::Wall:     return "Wall!";
        case CellType::GoldBar:  return "Collected a gold bar";
        case CellType::Stair:    return "Used a stair";
        case CellType::Teleport: return "Picked up a teleport";
        default:                 return "Moved";
    }
}

// Cell tile drawn with SFML
struct Cell {
    static constexpr int SIZE = 50;

    CellType type = CellType::Empty;
    int row = 0;
    int col = 0;

    Cell() = default;
    Cell(CellType t, int r, int c) : type(t), row(r), col(c) {}

    bool isPassable() const { return cellIsPassable(type); }

    void draw(sf::RenderWindow& window) const {
        sf::RectangleShape rect(sf::Vector2f(SIZE - 1.f, SIZE - 1.f));
        rect.setPosition(static_cast<float>(col * SIZE), static_cast<float>(row * SIZE));
        rect.setFillColor(cellColor(type));
        rect.setOutlineColor(sf::Color(80, 80, 80));
        rect.setOutlineThickness(1.f);
        window.draw(rect);
    }
};
