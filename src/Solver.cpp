#include "Solver.h"
#include "Board.h"

bool Solver::solve(Board &board)
{
    return solveRecursive(board);
}

bool Solver::solveRecursive(Board &board)
{
    return true;
}

bool Solver::findEmptyCell(Board &board, int &row, int &col)
{
    return false;
}

bool Solver::isValidMove(Board &board, int row, int col, int number)
{
    return false;
}