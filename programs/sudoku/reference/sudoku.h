#ifndef MINI_SUDOKU_H
#define MINI_SUDOKU_H
#include <stdint.h>
int sudoku_valid(const uint8_t grid[9][9]);
int sudoku_solve(uint8_t grid[9][9]);
#endif
