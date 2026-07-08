#pragma once

class Board;

class Solver
{
public:
    bool solve(Board &board);

private:
    bool solveRecursive(Board &board);
    bool findEmptyCell(Board &board, int &row, int &col);
    bool isValidMove(Board &board, int row, int col, int number);
};