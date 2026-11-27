#include "Grid.hpp"
#include <algorithm>
#include <utility>

Grid::Grid(unsigned int width, unsigned int height)
    : m_width(width),
      m_height(height),
      m_cells(width * height),
      m_rng(std::random_device{}())
{
}

void Grid::clear() {
    std::fill(m_cells.begin(), m_cells.end(), Cell{});
}

bool Grid::inBounds(int x, int y) const {
    return x >= 0 && x < static_cast<int>(m_width) &&
           y >= 0 && y < static_cast<int>(m_height);
}

Cell& Grid::at(int x, int y) {
    return m_cells[static_cast<size_t>(y) * m_width + static_cast<size_t>(x)];
}

const Cell& Grid::getCell(int x, int y) const {
    return m_cells[static_cast<size_t>(y) * m_width + static_cast<size_t>(x)];
}

void Grid::swapCells(int x1, int y1, int x2, int y2) {
    std::swap(at(x1, y1), at(x2, y2));
    at(x1, y1).updated = true;
    at(x2, y2).updated = true;
}

int Grid::randomSign() {
    std::uniform_int_distribution<int> dist(0, 1);
    return dist(m_rng) == 0 ? -1 : 1;
}

sf::Color Grid::generateColor(ElementType type) {
    std::uniform_int_distribution<int> offsetDist(-12, 12);
    int offset = offsetDist(m_rng);

    auto clampByte = [](int val) -> std::uint8_t {
        return static_cast<std::uint8_t>(std::clamp(val, 0, 255));
    };

    switch (type) {
        case ElementType::Sand:
            return sf::Color(clampByte(235 + offset), clampByte(200 + offset), clampByte(115 + offset));
        case ElementType::Water:
            return sf::Color(clampByte(35 + offset), clampByte(120 + offset), clampByte(225 + offset));
        case ElementType::Stone:
            return sf::Color(clampByte(110 + offset), clampByte(110 + offset), clampByte(115 + offset));
        case ElementType::Wood:
            return sf::Color(clampByte(120 + offset), clampByte(75 + offset), clampByte(40 + offset));
        case ElementType::Gunpowder:
            return sf::Color(clampByte(65 + offset), clampByte(65 + offset), clampByte(70 + offset));
        case ElementType::Fire: {
            std::uniform_int_distribution<int> greenDist(80, 210);
            return sf::Color(255, static_cast<std::uint8_t>(greenDist(m_rng)), 20);
        }
        case ElementType::Smoke:
            return sf::Color(clampByte(85 + offset), clampByte(85 + offset), clampByte(90 + offset));
        case ElementType::Empty:
        default:
            return sf::Color::Black;
    }
}

void Grid::setCell(int x, int y, ElementType type) {
    if (!inBounds(x, y)) return;

    Cell& cell = at(x, y);
    // Evitar sobrescribir píxeles ya ocupados si estamos pintando materiales (excepto al borrar)
    if (type != ElementType::Empty && cell.type != ElementType::Empty) {
        return;
    }

    cell.type = type;
    cell.color = generateColor(type);
    cell.updated = false;

    if (type == ElementType::Fire) {
        std::uniform_real_distribution<float> lifeDist(0.25f, 0.75f);
        cell.lifeTime = lifeDist(m_rng);
    } else if (type == ElementType::Smoke) {
        std::uniform_real_distribution<float> lifeDist(1.0f, 2.5f);
        cell.lifeTime = lifeDist(m_rng);
    } else {
        cell.lifeTime = 0.f;
    }
}

void Grid::paintCircle(int centerX, int centerY, int radius, ElementType type) {
    for (int dy = -radius; dy <= radius; ++dy) {
        for (int dx = -radius; dx <= radius; ++dx) {
            if (dx * dx + dy * dy <= radius * radius) {
                // Para materiales granulares/líquidos, añadir ligera dispersión al pintar
                if (type == ElementType::Sand || type == ElementType::Water || type == ElementType::Gunpowder) {
                    std::uniform_int_distribution<int> chance(0, 2);
                    if (chance(m_rng) != 0) continue;
                }
                setCell(centerX + dx, centerY + dy, type);
            }
        }
    }
}

void Grid::update(float dt) {
    // 1. Reiniciar bandera de actualización en toda la matriz
    for (auto& cell : m_cells) {
        cell.updated = false;
    }

    // 2. Recorrer de abajo hacia arriba (y = height - 1 hasta 0)
    for (int y = static_cast<int>(m_height) - 1; y >= 0; --y) {
        // Alternar dirección horizontal por fila para evitar sesgos hacia un lado
        bool leftToRight = (y % 2 == 0);

        for (int i = 0; i < static_cast<int>(m_width); ++i) {
            int x = leftToRight ? i : (static_cast<int>(m_width) - 1 - i);
            Cell& current = at(x, y);

            if (current.type == ElementType::Empty || current.updated) {
                continue;
            }

            switch (current.type) {
                case ElementType::Sand:
                    updateSand(x, y);
                    break;
                case ElementType::Water:
                    updateWater(x, y);
                    break;
                case ElementType::Gunpowder:
                    updateGunpowder(x, y);
                    break;
                case ElementType::Fire:
                    updateFire(x, y, dt);
                    break;
                case ElementType::Smoke:
                    updateSmoke(x, y, dt);
                    break;
                case ElementType::Stone:
                case ElementType::Wood:
                default:
                    break;
            }
        }
    }
}

void Grid::updateSand(int x, int y) {
    auto canDisplace = [this](int tx, int ty) {
        if (!inBounds(tx, ty)) return false;
        ElementType target = at(tx, ty).type;
        return target == ElementType::Empty || target == ElementType::Water || target == ElementType::Smoke;
    };

    if (canDisplace(x, y + 1)) {
        swapCells(x, y, x, y + 1);
        return;
    }

    int dir = randomSign();
    if (canDisplace(x + dir, y + 1)) {
        swapCells(x, y, x + dir, y + 1);
    } else if (canDisplace(x - dir, y + 1)) {
        swapCells(x, y, x - dir, y + 1);
    }
}

void Grid::updateGunpowder(int x, int y) {
    // Misma física granular que la arena
    updateSand(x, y);
}

void Grid::updateWater(int x, int y) {
    auto canMoveTo = [this](int tx, int ty) {
        if (!inBounds(tx, ty)) return false;
        ElementType target = at(tx, ty).type;
        return target == ElementType::Empty || target == ElementType::Smoke;
    };

    if (canMoveTo(x, y + 1)) {
        swapCells(x, y, x, y + 1);
        return;
    }

    int dir = randomSign();
    if (canMoveTo(x + dir, y + 1)) {
        swapCells(x, y, x + dir, y + 1);
        return;
    }
    if (canMoveTo(x - dir, y + 1)) {
        swapCells(x, y, x - dir, y + 1);
        return;
    }

    // Dispersión horizontal (tasa de flujo = 4 celdas para nivelado rápido)
    const int dispersionRate = 4;
    for (int step = 1; step <= dispersionRate; ++step) {
        if (canMoveTo(x + dir * step, y)) {
            if (step == dispersionRate || !canMoveTo(x + dir * (step + 1), y)) {
                swapCells(x, y, x + dir * step, y);
                return;
            }
        } else {
            break;
        }
    }

    for (int step = 1; step <= dispersionRate; ++step) {
        if (canMoveTo(x - dir * step, y)) {
            if (step == dispersionRate || !canMoveTo(x - dir * (step + 1), y)) {
                swapCells(x, y, x - dir * step, y);
                return;
            }
        } else {
            break;
        }
    }
}

void Grid::updateFire(int x, int y, float dt) {
    Cell& self = at(x, y);
    self.lifeTime -= dt;
    self.color = generateColor(ElementType::Fire); // Parpadeo térmico

    if (self.lifeTime <= 0.f) {
        std::uniform_int_distribution<int> smokeChance(0, 3);
        if (smokeChance(m_rng) == 0) {
            setCell(x, y, ElementType::Smoke);
        } else {
            self = Cell{};
        }
        return;
    }

    // Revisar vecindad de Moore (8 vecinos) para propagación térmica
    std::uniform_int_distribution<int> igniteDist(0, 100);
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;
            int nx = x + dx;
            int ny = y + dy;
            if (!inBounds(nx, ny)) continue;

            ElementType neighbor = at(nx, ny).type;
            if (neighbor == ElementType::Water) {
                // El agua extingue el fuego y genera vapor (humo)
                at(x, y) = Cell{};
                setCell(x, y, ElementType::Smoke);
                return;
            } else if (neighbor == ElementType::Gunpowder) {
                // Ignición rápida en cadena
                if (igniteDist(m_rng) < 75) {
                    at(nx, ny) = Cell{};
                    setCell(nx, ny, ElementType::Fire);
                }
            } else if (neighbor == ElementType::Wood) {
                // Combustión lenta
                if (igniteDist(m_rng) < 4) {
                    at(nx, ny) = Cell{};
                    setCell(nx, ny, ElementType::Fire);
                }
            }
        }
    }

    // Movimiento ascendente turbulento
    int dir = randomSign();
    if (inBounds(x + dir, y - 1) && at(x + dir, y - 1).type == ElementType::Empty) {
        swapCells(x, y, x + dir, y - 1);
    } else if (inBounds(x, y - 1) && at(x, y - 1).type == ElementType::Empty) {
        swapCells(x, y, x, y - 1);
    }
}

void Grid::updateSmoke(int x, int y, float dt) {
    Cell& self = at(x, y);
    self.lifeTime -= dt;

    if (self.lifeTime <= 0.f) {
        self = Cell{};
        return;
    }

    int dir = randomSign();
    if (inBounds(x, y - 1) && at(x, y - 1).type == ElementType::Empty) {
        swapCells(x, y, x, y - 1);
    } else if (inBounds(x + dir, y - 1) && at(x + dir, y - 1).type == ElementType::Empty) {
        swapCells(x, y, x + dir, y - 1);
    } else if (inBounds(x - dir, y - 1) && at(x - dir, y - 1).type == ElementType::Empty) {
        swapCells(x, y, x - dir, y - 1);
    }
}