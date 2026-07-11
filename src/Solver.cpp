#include "Solver.h"
#include "Board.h"

bool Solver::solve(Board &board)
{
    return board.solveSudoku();
}