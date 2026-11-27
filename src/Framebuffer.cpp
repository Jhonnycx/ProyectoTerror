#include "Framebuffer.hpp"

Framebuffer::Framebuffer(unsigned int width, unsigned int height)
    : m_width(width),
      m_height(height),
      m_pixels(width * height * 4, 0),
      m_texture({width, height}),
      m_sprite(m_texture)
{
    // Mantener los píxeles nítidos (sin difuminado bilineal) al escalar
    //m_texture.setSmooth(false);
}

void Framebuffer::clear(sf::Color color) {
    for (size_t i = 0; i < m_pixels.size(); i += 4) {
        m_pixels[i]     = color.r;
        m_pixels[i + 1] = color.g;
        m_pixels[i + 2] = color.b;
        m_pixels[i + 3] = color.a;
    }
}

void Framebuffer::setPixel(unsigned int x, unsigned int y, sf::Color color) {
    if (x >= m_width || y >= m_height) return;

    size_t index = (y * m_width + x) * 4;
    m_pixels[index]     = color.r;
    m_pixels[index + 1] = color.g;
    m_pixels[index + 2] = color.b;
    m_pixels[index + 3] = color.a;

    
}

void Framebuffer::render(sf::RenderWindow& window) {
    // Volcar los bytes de la RAM a la textura en GPU en una sola operación
    m_texture.update(m_pixels.data());
    //m_sprite.setTextureRect({static_cast<int>(brushSize), static_cast<int>(brushSize)});

    // Escalar el sprite al tamaño actual de la ventana
    sf::Vector2u winSize = window.getSize();
    m_sprite.setScale({
        static_cast<float>(winSize.x) / static_cast<float>(m_width),
        static_cast<float>(winSize.y) / static_cast<float>(m_height)
    });

    window.draw(m_sprite);

    /*
    for ( int i = 0; i < m_width; i++){
            for (int j = 0; j < m_height; j++){
                sf::RectangleShape rectangle({4.f, 4.f});
                rectangle.setPosition({i*5.f, j*4.f});
                rectangle.setFillColor(sf::Color(255, 0, 0)); // Color rojo
                window.draw(rectangle);
            }
        }
    */
    
}