#pragma once

#include <SFML/Graphics/Color.hpp>
#include <vector>
#include <cstdint>
#include <random>

enum class ElementType : std::uint8_t {
    Empty = 0,
    Sand,
    Water,
    Stone,
    Wood,
    Gunpowder,
    Fire,
    Smoke
};

struct Cell {
    ElementType type = ElementType::Empty;
    sf::Color color = sf::Color::Black;
    float lifeTime = 0.f;
    bool updated = false;
};

class Grid {
public:
    Grid(unsigned int width, unsigned int height);

    void clear();
    void setCell(int x, int y, ElementType type);
    void paintCircle(int centerX, int centerY, int radius, ElementType type);
    void update(float dt);

    bool inBounds(int x, int y) const;
    const Cell& getCell(int x, int y) const;

    unsigned int getWidth() const { return m_width; }
    unsigned int getHeight() const { return m_height; }

private:
    unsigned int m_width;
    unsigned int m_height;
    std::vector<Cell> m_cells;
    std::mt19937 m_rng;

    Cell& at(int x, int y);
    void swapCells(int x1, int y1, int x2, int y2);
    sf::Color generateColor(ElementType type);
    int randomSign();

    // Reglas de física y reacción por tipo de elemento
    void updateSand(int x, int y);
    void updateWater(int x, int y);
    void updateGunpowder(int x, int y);
    void updateFire(int x, int y, float dt);
    void updateSmoke(int x, int y, float dt);
};