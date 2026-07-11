#include "Board.h"
#include <stdexcept>
#include <string>
#include <iostream>

Board::Board()
{
    loadPuzzle();

    if (!font.openFromFile("../assets/fonts/Roboto_Condensed-Bold.ttf"))
    {
        throw std::runtime_error("Failed to load font!");
    }
}

void Board::draw(sf::RenderWindow &window)
{
    drawSelection(window);

    drawNumbers(window);

    drawTimer(window);

    drawMistakes(window);

    drawGrid(window);

    if (isSolved())
    {
        drawWinPopup(window);
    }

    if (isGameOver())
    {
        drawGameOverPopup(window);
    }
}

void Board::drawSelection(sf::RenderWindow &window)
{
    if (selectedRow == -1 || selectedCol == -1)
        return;

    sf::RectangleShape highlight({cellSize, cellSize});

    highlight.setPosition({startX + selectedCol * cellSize,
                           startY + selectedRow * cellSize});

    highlight.setFillColor(sf::Color(173, 216, 230));

    window.draw(highlight);
}

void Board::drawNumbers(sf::RenderWindow &window)
{
    for (int row = 0; row < 9; row++)
    {
        for (int col = 0; col < 9; col++)
        {
            if (grid[row][col] == 0)
                continue;

            sf::Text text(font);

            text.setString(std::to_string(grid[row][col]));
            text.setCharacterSize(30);

            if (fixed[row][col])
            {
                text.setFillColor(sf::Color(25, 60, 160));
            }
            else if (wrongCell[row][col])
            {
                text.setFillColor(sf::Color::Red);
            }
            else
            {
                text.setFillColor(sf::Color::Black);
            }

            sf::FloatRect bounds = text.getLocalBounds();

            text.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                            bounds.position.y + bounds.size.y / 2.f});

            text.setPosition({startX + col * cellSize + cellSize / 2.f,
                              startY + row * cellSize + cellSize / 2.f});

            window.draw(text);
        }
    }
}

void Board::drawGrid(sf::RenderWindow &window)
{
    for (int i = 0; i <= 9; i++)
    {
        sf::RectangleShape vertical;

        vertical.setSize(
            (i % 3 == 0)
                ? sf::Vector2f(3.f, cellSize * 9)
                : sf::Vector2f(1.f, cellSize * 9));

        vertical.setPosition({startX + i * cellSize,
                              startY});

        vertical.setFillColor(sf::Color::Black);

        window.draw(vertical);
    }

    for (int i = 0; i <= 9; i++)
    {
        sf::RectangleShape horizontal;

        horizontal.setSize(
            (i % 3 == 0)
                ? sf::Vector2f(cellSize * 9, 3.f)
                : sf::Vector2f(cellSize * 9, 1.f));

        horizontal.setPosition({startX,
                                startY + i * cellSize});

        horizontal.setFillColor(sf::Color::Black);

        window.draw(horizontal);
    }
}

void Board::drawTimer(sf::RenderWindow &window)
{
    sf::Time elapsed = getElapsedTime();

    int totalSeconds = static_cast<int>(elapsed.asSeconds());

    int minutes = totalSeconds / 60;

    int seconds = totalSeconds % 60;

    sf::Text timerText(font);

    std::string timeString =
        (minutes < 10 ? "0" : "") +
        std::to_string(minutes) +
        ":" +
        (seconds < 10 ? "0" : "") +
        std::to_string(seconds);

    timerText.setString("Time: " + timeString);

    timerText.setCharacterSize(24);

    timerText.setFillColor(sf::Color(25, 60, 160));

    centerText(timerText,
               {250.f, 640.f}); // <-- Only this

    window.draw(timerText);
}

void Board::drawMistakes(sf::RenderWindow &window)
{
    sf::Text mistakeText(font);

    mistakeText.setString(
        "Mistakes: " +
        std::to_string(mistakes) +
        " / " +
        std::to_string(maxMistakes));

    mistakeText.setCharacterSize(24);

    if (mistakes == 0)
    {
        mistakeText.setFillColor(sf::Color(25, 60, 160));
    }
    else if (mistakes < maxMistakes)
    {
        mistakeText.setFillColor(sf::Color(255, 140, 0));
    }
    else
    {
        mistakeText.setFillColor(sf::Color::Red);
    }

    centerText(mistakeText,
               {520.f, 640.f}); // <-- Only this

    window.draw(mistakeText);
}

void Board::drawPopup(sf::RenderWindow &window,
                      const sf::Color &overlayColor,
                      const std::string &titleText,
                      const std::string &messageText)
{
    // Background overlay
    sf::RectangleShape overlay({900.f, 700.f});
    overlay.setFillColor(overlayColor);
    window.draw(overlay);

    // Title
    sf::Text title(font);

    title.setString(titleText);

    title.setCharacterSize(50);

    title.setFillColor(sf::Color::White);

    centerText(title, {450, 250});

    window.draw(title);

    // Message
    sf::Text message(font);
    message.setString(messageText);
    message.setCharacterSize(28);
    message.setFillColor(sf::Color::White);

    centerText(message,
               {450.f, 330.f});

    window.draw(message);

    // Reset instruction
    sf::Text reset(font);
    reset.setString("Press Reset to play again");
    reset.setCharacterSize(24);
    reset.setFillColor(sf::Color::Yellow);

    centerText(reset,
               {450.f, 390.f});

    window.draw(reset);
}

void Board::drawWinPopup(sf::RenderWindow &window)
{
    drawPopup(window,
              sf::Color(0, 120, 0, 170),
              "CONGRATULATIONS!",
              "You solved the Sudoku!");
}

void Board::drawGameOverPopup(sf::RenderWindow &window)
{
    drawPopup(window,
              sf::Color(0, 0, 0, 170),
              "GAME OVER",
              "You made 3 mistakes!");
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
    if (isGameOver())
        return;

    if (selectedRow == -1 || selectedCol == -1)
        return;

    if (fixed[selectedRow][selectedCol])
        return;

    grid[selectedRow][selectedCol] = number;

    if (isValidMove(selectedRow, selectedCol, number))
    {
        wrongCell[selectedRow][selectedCol] = false;
    }
    else
    {
        // Count only the first time this cell becomes wrong
        if (!wrongCell[selectedRow][selectedCol])
        {
            mistakes++;
        }

        wrongCell[selectedRow][selectedCol] = true;
    }
}
void Board::clearCell()
{
    if (selectedRow == -1 || selectedCol == -1)
        return;

    if (fixed[selectedRow][selectedCol])
        return;

    grid[selectedRow][selectedCol] = 0;

    wrongCell[selectedRow][selectedCol] = false;
}

void Board::giveHint()
{
    // Save current board
    int original[9][9];
    copyGrid(original);

    // Solve the current board
    solveSudoku();

    // Save solved board
    int solved[9][9];
    copyGrid(solved);

    // Restore original board
    restoreGrid(original);

    // Reveal first empty cell
    // No cell selected
    if (selectedRow == -1 || selectedCol == -1)
    {
        return;
    }

    // Selected cell already has a number
    if (grid[selectedRow][selectedCol] != 0)
    {
        std::cout << "Select an empty cell for a hint!"
                  << std::endl;
        return;
    }

    // Fill only the selected cell
    grid[selectedRow][selectedCol] =
        solved[selectedRow][selectedCol];

    wrongCell[selectedRow][selectedCol] = false;
}
void Board::resetBoard()
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            grid[i][j] = originalGrid[i][j];

            wrongCell[i][j] = false;
        }
    }

    selectedRow = -1;
    selectedCol = -1;
    mistakes = 0;

    gameClock.restart();

    timerRunning = true;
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
void Board::restoreGrid(int source[9][9])
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            grid[i][j] = source[i][j];
        }
    }
}
sf::Time Board::getElapsedTime() const
{
    return gameClock.getElapsedTime();
}
int Board::getMistakes() const
{
    return mistakes;
}

bool Board::isGameOver() const
{
    return mistakes >= maxMistakes;
}

bool Board::isSolved() const
{
    return checkRows() &&
           checkColumns() &&
           checkBoxes();
}
bool Board::checkRows() const
{
    for (int row = 0; row < 9; row++)
    {
        bool used[10] = {false};

        for (int col = 0; col < 9; col++)
        {
            int value = grid[row][col];

            if (value == 0)
                return false;

            if (used[value])
                return false;

            used[value] = true;
        }
    }

    return true;
}

bool Board::checkColumns() const
{
    for (int col = 0; col < 9; col++)
    {
        bool used[10] = {false};

        for (int row = 0; row < 9; row++)
        {
            int value = grid[row][col];

            if (value == 0)
                return false;

            if (used[value])
                return false;

            used[value] = true;
        }
    }

    return true;
}

bool Board::checkBoxes() const
{
    for (int boxRow = 0; boxRow < 9; boxRow += 3)
    {
        for (int boxCol = 0; boxCol < 9; boxCol += 3)
        {
            bool used[10] = {false};

            for (int row = boxRow; row < boxRow + 3; row++)
            {
                for (int col = boxCol; col < boxCol + 3; col++)
                {
                    int value = grid[row][col];

                    if (value == 0)
                        return false;

                    if (used[value])
                        return false;

                    used[value] = true;
                }
            }
        }
    }

    return true;
}

void Board::centerText(sf::Text &text,
                       sf::Vector2f position)
{
    sf::FloatRect bounds = text.getLocalBounds();

    text.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                    bounds.position.y + bounds.size.y / 2.f});

    text.setPosition(position);
}

void Board::setDifficulty(Difficulty difficulty)
{
    currentDifficulty = difficulty;

    currentPuzzle = 0;

    loadPuzzle();
}
void Board::newGame()
{
    currentPuzzle++;

    loadPuzzle();
}
void Board::loadPuzzle()
{
    int (*puzzle)[9];

    switch (currentDifficulty)
    {
    case Difficulty::Easy:
        puzzle = easyPuzzles[currentPuzzle % 2];
        break;

    case Difficulty::Medium:
        puzzle = easyPuzzles[currentPuzzle % 2]; // Temporary
        break;

    case Difficulty::Hard:
        puzzle = easyPuzzles[currentPuzzle % 2]; // Temporary
        break;
    }
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            grid[i][j] = puzzle[i][j];
            originalGrid[i][j] = puzzle[i][j];

            fixed[i][j] = (puzzle[i][j] != 0);
            wrongCell[i][j] = false;
        }
    }

    selectedRow = -1;
    selectedCol = -1;

    mistakes = 0;

    gameClock.restart();

    timerRunning = true;
}