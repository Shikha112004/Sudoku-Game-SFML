#include "Board.h"
#include <stdexcept>
#include <string>
#include <iostream>

Board::Board()
{
    int puzzle[9][9] =
        {
            {5, 3, 0, 0, 7, 0, 0, 0, 0},
            {6, 0, 0, 1, 9, 5, 0, 0, 0},
            {0, 9, 8, 0, 0, 0, 0, 6, 0},
            {8, 0, 0, 0, 6, 0, 0, 0, 3},
            {4, 0, 0, 8, 0, 3, 0, 0, 1},
            {7, 0, 0, 0, 2, 0, 0, 0, 6},
            {0, 6, 0, 0, 0, 0, 2, 8, 0},
            {0, 0, 0, 4, 1, 9, 0, 0, 5},
            {0, 0, 0, 0, 8, 0, 0, 7, 9}};

    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            grid[i][j] = puzzle[i][j];

            if (puzzle[i][j] == 0)
                fixed[i][j] = false;
            else
                fixed[i][j] = true;
        }
    }

    // Load font
    if (!font.openFromFile("../assets/fonts/Roboto_Condensed-Bold.ttf"))
    {
        throw std::runtime_error("Failed to load font!");
    }
}

void Board::draw(sf::RenderWindow &window)
{
    // Highlight selected cell
    if (selectedRow != -1 && selectedCol != -1)
    {
        sf::RectangleShape highlight({cellSize, cellSize});

        highlight.setPosition({startX + selectedCol * cellSize,
                               startY + selectedRow * cellSize});

        highlight.setFillColor(sf::Color(173, 216, 230));

        window.draw(highlight);
    }

    // Draw numbers
    for (int row = 0; row < 9; row++)
    {
        for (int col = 0; col < 9; col++)
        {
            if (grid[row][col] != 0)
            {
                sf::Text text(font);

                text.setString(std::to_string(grid[row][col]));
                text.setCharacterSize(30);

                // Color of numbers
                if (fixed[row][col])
                {
                    // Original puzzle numbers
                    text.setFillColor(sf::Color(25, 60, 160));
                }
                else
                {
                    // Player entered numbers
                    text.setFillColor(sf::Color::Black);
                }

                // Center the text inside the cell
                sf::FloatRect bounds = text.getLocalBounds();

                text.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                                bounds.position.y + bounds.size.y / 2.f});

                text.setPosition({startX + col * cellSize + cellSize / 2.f,
                                  startY + row * cellSize + cellSize / 2.f});

                window.draw(text);
            }
        }
    }

    // Draw vertical lines
    for (int i = 0; i <= 9; i++)
    {
        sf::RectangleShape line;

        if (i % 3 == 0)
            line.setSize({3.f, cellSize * 9});
        else
            line.setSize({1.f, cellSize * 9});

        line.setPosition({startX + i * cellSize,
                          startY});

        line.setFillColor(sf::Color::Black);

        window.draw(line);
    }

    // Draw horizontal lines
    for (int i = 0; i <= 9; i++)
    {
        sf::RectangleShape line;

        if (i % 3 == 0)
            line.setSize({cellSize * 9, 3.f});
        else
            line.setSize({cellSize * 9, 1.f});

        line.setPosition({startX,
                          startY + i * cellSize});

        line.setFillColor(sf::Color::Black);

        window.draw(line);
    }
}
void Board::selectCell(int mouseX, int mouseY)
{
    if (mouseX < startX || mouseY < startY)
        return;

    int col = (mouseX - startX) / cellSize;
    int row = (mouseY - startY) / cellSize;

    if (row >= 0 && row < 9 && col >= 0 && col < 9)
    {
        selectedRow = row;
        selectedCol = col;
    }
}

void Board::setNumber(int number)
{

    std::cout << "Pressed: " << number << std::endl;

    if (selectedRow == -1 || selectedCol == -1)
        return;

    if (fixed[selectedRow][selectedCol])
        return;

    if (isValidMove(selectedRow, selectedCol, number))
    {
        grid[selectedRow][selectedCol] = number;
    }
}

void Board::clearCell()
{
    if (selectedRow == -1 || selectedCol == -1)
        return;

    if (fixed[selectedRow][selectedCol])
        return;

    grid[selectedRow][selectedCol] = 0;
}

bool Board::isValidMove(int row, int col, int number)
{
    // Check row
    for (int i = 0; i < 9; i++)
    {
        if (i != col && grid[row][i] == number)
            return false;
    }

    // Check column
    for (int i = 0; i < 9; i++)
    {
        if (i != row && grid[i][col] == number)
            return false;
    }

    // 3x3 Box
    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;

    for (int i = startRow; i < startRow + 3; i++)
    {
        for (int j = startCol; j < startCol + 3; j++)
        {
            if ((i != row || j != col) && grid[i][j] == number)
                return false;
        }
    }

    return true;
}

bool Board::solveSudoku()
{
    int row, col;

    // Find an empty cell
    if (!findEmptyCell(row, col))
    {
        return true; // Puzzle solved
    }

    // Try numbers 1 to 9
    for (int num = 1; num <= 9; num++)
    {
        if (isValidMove(row, col, num))
        {
            // Place the number
            grid[row][col] = num;

            // Solve the remaining puzzle
            if (solveSudoku())
            {
                return true;
            }

            // Backtrack
            grid[row][col] = 0;
        }
    }

    return false;
}

bool Board::findEmptyCell(int &row, int &col)
{
    for (row = 0; row < 9; row++)
    {
        for (col = 0; col < 9; col++)
        {
            if (grid[row][col] == 0)
            {
                return true;
            }
        }
    }

    return false;
}

int Board::getCell(int row, int col) const
{
    return grid[row][col];
}

void Board::setCell(int row, int col, int value)
{
    grid[row][col] = value;
}

void Board::copyGrid(int destination[9][9]) const
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            destination[i][j] = grid[i][j];
        }
    }
}

void Board::revealHint(int row, int col, int value)
{
    if (!fixed[row][col])
    {
        grid[row][col] = value;
    }
}