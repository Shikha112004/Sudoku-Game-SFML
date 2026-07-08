#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Button
{
public:
    Button(
        const sf::Vector2f &size,
        const sf::Vector2f &position,
        const sf::Font &font,
        const std::string &text);

    void draw(sf::RenderWindow &window);

    bool isClicked(sf::Vector2f mousePos);

    bool isHovered(sf::Vector2f mousePos);

private:
    sf::RectangleShape shape;
    sf::Text label;
};