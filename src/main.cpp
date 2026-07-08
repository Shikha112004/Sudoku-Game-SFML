#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>

#include "Board.h"

#include "Button.h"
#include <stdexcept>

#include "Solver.h"

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({900, 700}),
        "Sudoku Game");

    Board board;
    Solver solver;

    sf::Font font;

    if (!font.openFromFile("../assets/fonts/Roboto_Condensed-Bold.ttf"))
    {
        throw std::runtime_error("Failed to load button font!");
    }

    Button solveButton(
        {160.f, 50.f},
        {680.f, 120.f},
        font,
        "Solve");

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
                    sf::Vector2f mousePos(
                        static_cast<float>(mousePressed->position.x),
                        static_cast<float>(mousePressed->position.y));

                    if (solveButton.isClicked(mousePos))
                    {
                        solver.solve(board);
                    }
                    else
                    {
                        board.selectCell(
                            mousePressed->position.x,
                            mousePressed->position.y);
                    }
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
            }
        }

        window.clear(sf::Color(245, 245, 245));

        board.draw(window);

        solveButton.draw(window);

        window.display();
    }

    return 0;
}