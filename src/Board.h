#pragma once

#include <SFML/Graphics.hpp>

#include <SFML/System.hpp>

class Solver;

enum class Difficulty
{
    Easy,
    Medium,
    Hard
};

class Board
{
    friend class Solver;

public:
    Board();

    void draw(sf::RenderWindow &window);

    void selectCell(int mouseX, int mouseY);

    void setNumber(int number);

    void clearCell();

    void giveHint();

    bool isValidMove(int row, int col, int number);

    bool solveSudoku();

    bool findEmptyCell(int &row, int &col);

    void copyGrid(int destination[9][9]) const;

    void restoreGrid(int source[9][9]);

    void resetBoard();

    int getMistakes() const;
    bool isGameOver() const;
    bool isSolved() const;

    bool checkRows() const;
    bool checkColumns() const;
    bool checkBoxes() const;

    sf::Time getElapsedTime() const;

    void setDifficulty(Difficulty difficulty);

    void newGame();

    void loadPuzzle();

private:
    float startX = 100.f;
    float startY = 50.f;
    float cellSize = 60.f;

    int selectedRow = -1;
    int selectedCol = -1;

    int grid[9][9];
    int originalGrid[9][9];
    bool fixed[9][9];
    bool wrongCell[9][9];

    int mistakes = 0;
    const int maxMistakes = 3;

    sf::Font font;

    sf::Clock gameClock;
    bool timerRunning = true;

    void drawGrid(sf::RenderWindow &window);
    void drawNumbers(sf::RenderWindow &window);
    void drawSelection(sf::RenderWindow &window);

    void drawTimer(sf::RenderWindow &window);
    void drawMistakes(sf::RenderWindow &window);

    void drawWinPopup(sf::RenderWindow &window);
    void drawGameOverPopup(sf::RenderWindow &window);

    void drawPopup(sf::RenderWindow &window,
                   const sf::Color &overlayColor,
                   const std::string &title,
                   const std::string &message);

    void centerText(sf::Text &text,
                    sf::Vector2f position);

    Difficulty currentDifficulty = Difficulty::Easy;

    int currentPuzzle = 0;

    int easyPuzzles[2][9][9] =
        {
            {{5, 3, 0, 0, 7, 0, 0, 0, 0},
             {6, 0, 0, 1, 9, 5, 0, 0, 0},
             {0, 9, 8, 0, 0, 0, 0, 6, 0},
             {8, 0, 0, 0, 6, 0, 0, 0, 3},
             {4, 0, 0, 8, 0, 3, 0, 0, 1},
             {7, 0, 0, 0, 2, 0, 0, 0, 6},
             {0, 6, 0, 0, 0, 0, 2, 8, 0},
             {0, 0, 0, 4, 1, 9, 0, 0, 5},
             {0, 0, 0, 0, 8, 0, 0, 7, 9}},

            {{0, 0, 0, 2, 6, 0, 7, 0, 1},
             {6, 8, 0, 0, 7, 0, 0, 9, 0},
             {1, 9, 0, 0, 0, 4, 5, 0, 0},
             {8, 2, 0, 1, 0, 0, 0, 4, 0},
             {0, 0, 4, 6, 0, 2, 9, 0, 0},
             {0, 5, 0, 0, 0, 3, 0, 2, 8},
             {0, 0, 9, 3, 0, 0, 0, 7, 4},
             {0, 4, 0, 0, 5, 0, 0, 3, 6},
             {7, 0, 3, 0, 1, 8, 0, 0, 0}}};
};