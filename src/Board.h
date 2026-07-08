#pragma once

#include <SFML/Graphics.hpp>

class Board
{
public:
    Board();

    void draw(sf::RenderWindow &window);

    void selectCell(int mouseX, int mouseY);

    void setNumber(int number);

    void clearCell();

    bool isValidMove(int row, int col, int number);

    bool solveSudoku();

    bool findEmptyCell(int &row, int &col);

    int getCell(int row, int col) const;

    void setCell(int row, int col, int value);

    void copyGrid(int destination[9][9]) const;

    void revealHint(int row, int col, int value);

private:
    float startX = 100.f;
    float startY = 50.f;
    float cellSize = 60.f;

    int selectedRow = -1;
    int selectedCol = -1;

    int grid[9][9];
    bool fixed[9][9];

    sf::Font font;
};