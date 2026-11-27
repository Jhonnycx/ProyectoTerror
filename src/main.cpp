#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include "Framebuffer.hpp"
#include "Grid.hpp"

int main() { 
    sf::Clock clock;
    ElementType type[8] = {ElementType::Sand, ElementType::Water, ElementType::Stone, ElementType::Wood, ElementType::Gunpowder, ElementType::Fire, ElementType::Smoke, ElementType::Empty};
    ElementType selectedType;
   sf::Font font;
    if (!font.openFromFile("Minecraft.ttf")) {
        std::cerr << "Error al cargar la fuente" << std::endl;
        return -1; // Manejar el error...
    }
    sf::Text text(font);
    text.setCharacterSize(30.f);
    sf::Text fpsText(font, "FPS: 0", 30); // En SFML 3 el constructor exige (font, string, characterSize)
    fpsText.setFillColor(sf::Color::White);
    fpsText.setPosition({1100.f, 35.f}); // Debajo de tu texto de elemento actual

    int frameCount = 0;
    float fpsTimer = 0.f;
    

    
    // Resolución de la ventana real
    sf::RenderWindow window(sf::VideoMode({1280, 800}), "Simulador SANDBOX - Automata Celular");
    //window.setFramerateLimit(60);
    sf::CircleShape pincel(30.f);
    pincel.setFillColor(sf::Color::Transparent);
    pincel.setOutlineThickness(1.f);
    // Resolución interna baja (estilo retro 16:10) donde ocurrirá el raycasting
    const unsigned int internalWidth = 320;
    const unsigned int internalHeight = 200;
    unsigned int size = internalWidth * internalHeight; 
    Framebuffer fb(internalWidth, internalHeight);
    Grid grid(internalWidth, internalHeight);

    unsigned int *board = new unsigned int[size];

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        sf::Vector2i pMouse = sf::Mouse::getPosition(window);
        int gridX = pMouse.x / 4;
        int gridY = pMouse.y / 4;
        int radio = static_cast<int>(pincel.getRadius() / 4.f);

        

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()){
                window.close();
            }
            if (const auto* wheelScrolled = event->getIf<sf::Event::MouseWheelScrolled>()){
                if (wheelScrolled->wheel == sf::Mouse::Wheel::Vertical){
                     if(wheelScrolled->delta > 0 && pincel.getRadius() > 0.f){
                        pincel.setRadius(radio + 3.f);
                        //fb.setPixel(posicion.x / 4, posicion.y / 4, sf::Color(255, 0, 0)); // Color rojo
                            }else if(wheelScrolled->delta < 0){
                        pincel.setRadius(radio - 3.f);
                    
                    }
                }
            }
            
        }
         if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1)){
                selectedType = type[0]; //Arena
                text.setString("Arena");
                text.setFillColor(sf::Color::Yellow);
            } else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2)){
                selectedType = type[1]; //Agua
                text.setString("Agua");
                text.setFillColor(sf::Color::Blue);
            } else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3)){
                selectedType = type[2]; //Piedra
                text.setString("Piedra"); 
                text.setFillColor(sf::Color(128, 128, 128)); // Gris             
            } else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num4)){
                selectedType = type[3]; // Madera
                text.setString("Madera");
                text.setFillColor(sf::Color(111, 78, 55));
            } else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num5)){
                selectedType = type[4]; // Polvora
                text.setString("Polvora");
                text.setFillColor(sf::Color::Cyan);
            } else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num6)){
                selectedType = type[5]; // Fuego
                text.setString("Fuego");
                text.setFillColor(sf::Color::Magenta);
            } else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num7)){
                selectedType = type[6]; // Humo
                text.setString("Humo");
                text.setFillColor(sf::Color::Red);
            } else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num8)){
                selectedType = type[7]; // Vacio
                text.setString("Borrador");
                text.setFillColor(sf::Color::White);
            }
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)){
            
             // Cambia esto según el tipo de elemento que quieras pintar
            grid.paintCircle(pMouse.x / 4, pMouse.y / 4, pincel.getRadius() / 4.f, selectedType);
        }

        // Acumular frames y tiempo transcurrido
        frameCount++;
        fpsTimer += dt;

        // Actualizar el texto cada 0.25 segundos para una lectura estable
        if (fpsTimer >= 0.25f) {
            int currentFps = static_cast<int>(frameCount / fpsTimer);
            fpsText.setString("FPS: " + std::to_string(currentFps));
    
             // Reiniciar acumuladores
            frameCount = 0;
            fpsTimer = 0.f;
        }
       for (unsigned int y = 0; y < internalHeight; ++y) {
            for (unsigned int x = 0; x < internalWidth; ++x) {
                 fb.setPixel(x, y, grid.getCell(x, y).color);
                }
            }
            
        grid.update(dt);
        pincel.setPosition({pMouse.x - pincel.getRadius(), pMouse.y - pincel.getRadius()});
        text.setPosition({20.f, 20.f});
        window.clear();
        fb.render(window);
        window.draw(pincel);
        window.draw(text);
        window.draw(fpsText);   
        window.display();

    } 
        
        

    return 0;
    }
    



    
