#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>

#include "Board.h"

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({900, 700}),
        "Sudoku Game");

    Board board;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto *mousePressed =
                    event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mousePressed->button ==
                    sf::Mouse::Button::Left)
                {
                    board.selectCell(
                        mousePressed->position.x,
                        mousePressed->position.y);
                }
            }
            // keyboard
            if (const auto *textEntered =
                    event->getIf<sf::Event::TextEntered>())
            {
                char ch = static_cast<char>(textEntered->unicode);

                if (ch >= '1' && ch <= '9')
                {
                    board.setNumber(ch - '0');
                }
            }

            if (const auto *keyPressed =
                    event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Backspace ||
                    keyPressed->code == sf::Keyboard::Key::Delete)
                {
                    board.clearCell();
                }

                if (keyPressed->code == sf::Keyboard::Key::S)
                {
                    board.solveSudoku();
                }
            }
        }

        window.clear(sf::Color(245, 245, 245));

        board.draw(window);

        window.display();
    }

    return 0;
}