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
    void update(sf::Vector2f mousePos);

private:
    sf::RectangleShape shape;
    sf::Text label;

    bool hovered = false;

    sf::Color normalColor = sf::Color(0, 120, 215);
    sf::Color hoverColor = sf::Color(30, 144, 255);
};