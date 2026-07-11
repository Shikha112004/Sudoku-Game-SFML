#include <SFML/Graphics.hpp>
#include <optional>
#include <stdexcept>

#include "Board.h"
#include "Button.h"
#include "Solver.h"

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({1000, 750}),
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

    Button hintButton(
        {160.f, 50.f},
        {680.f, 190.f},
        font,
        "Hint");

    Button resetButton(
        {160.f, 50.f},
        {680.f, 260.f},
        font,
        "Reset");

    Button newGameButton(
        {160.f, 50.f},
        {680.f, 330.f},
        font,
        "New Game");
    Button easyButton(
        {160.f, 50.f},
        {680.f, 400.f},
        font,
        "Easy");

    Button mediumButton(
        {160.f, 50.f},
        {680.f, 470.f},
        font,
        "Medium");

    Button hardButton(
        {160.f, 50.f},
        {680.f, 540.f},
        font,
        "Hard");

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
                    else if (hintButton.isClicked(mousePos))
                    {
                        board.giveHint();
                    }
                    else if (resetButton.isClicked(mousePos))
                    {
                        board.resetBoard();
                    }
                    else if (newGameButton.isClicked(mousePos))
                    {
                        board.newGame();
                    }
                    else if (easyButton.isClicked(mousePos))
                    {
                        board.setDifficulty(Difficulty::Easy);
                    }

                    else if (mediumButton.isClicked(mousePos))
                    {
                        board.setDifficulty(Difficulty::Medium);
                    }

                    else if (hardButton.isClicked(mousePos))
                    {
                        board.setDifficulty(Difficulty::Hard);
                    }
                    else
                    {
                        board.selectCell(
                            mousePressed->position.x,
                            mousePressed->position.y);
                    }
                }
            }
            if (const auto *mouseMoved =
                    event->getIf<sf::Event::MouseMoved>())
            {
                sf::Vector2f mousePos(
                    static_cast<float>(mouseMoved->position.x),
                    static_cast<float>(mouseMoved->position.y));

                solveButton.update(mousePos);
                hintButton.update(mousePos);
                resetButton.update(mousePos);
                newGameButton.update(mousePos);

                easyButton.update(mousePos);
                mediumButton.update(mousePos);
                hardButton.update(mousePos);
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
        hintButton.draw(window);
        resetButton.draw(window);
        newGameButton.draw(window);
        easyButton.draw(window);

        mediumButton.draw(window);

        hardButton.draw(window);

        window.display();
    }

    return 0;
}