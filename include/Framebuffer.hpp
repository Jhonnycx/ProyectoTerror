#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdint>

class Framebuffer {
public:
    Framebuffer(unsigned int width, unsigned int height);
    void clear(sf::Color color);
    void setPixel(unsigned int x, unsigned int y, sf::Color color);
    void render(sf::RenderWindow& window);

private:
    unsigned int m_width;
    unsigned int m_height;
    std::vector<std::uint8_t> m_pixels; // Arreglo RGBA en RAM
    sf::Texture m_texture;
    sf::Sprite m_sprite;
};