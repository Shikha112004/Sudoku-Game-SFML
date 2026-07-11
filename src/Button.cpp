#include "Button.h"

Button::Button(
    const sf::Vector2f &size,
    const sf::Vector2f &position,
    const sf::Font &font,
    const std::string &text)
    : label(font)
{
    shape.setSize(size);
    shape.setPosition(position);

    shape.setFillColor(normalColor);

    shape.setOutlineThickness(2.f);
    shape.setOutlineColor(sf::Color::Black);

    label.setString(text);

    label.setCharacterSize(24);

    label.setFillColor(sf::Color::White);

    sf::FloatRect bounds = label.getLocalBounds();

    label.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                     bounds.position.y + bounds.size.y / 2.f});

    label.setPosition({position.x + size.x / 2.f,
                       position.y + size.y / 2.f});
}

void Button::draw(sf::RenderWindow &window)
{
    window.draw(shape);
    window.draw(label);
}

bool Button::isClicked(sf::Vector2f mousePos)
{
    return shape.getGlobalBounds().contains(mousePos);
}

bool Button::isHovered(sf::Vector2f mousePos)
{
    return shape.getGlobalBounds().contains(mousePos);
}

void Button::update(sf::Vector2f mousePos)
{
    hovered = shape.getGlobalBounds().contains(mousePos);

    if (hovered)
    {
        shape.setFillColor(hoverColor);
        shape.setScale({1.05f, 1.05f});
    }
    else
    {
        shape.setFillColor(normalColor);
        shape.setScale({1.f, 1.f});
    }
}