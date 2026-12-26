#ifndef MINI_PROGRAMS_SUDOKU_H
#define MINI_PROGRAMS_SUDOKU_H
#include <stdint.h>

typedef struct {
    uint8_t cells[81];
} Sudoku;

/* 0 = invalid/unsatisfiable, 1 = exactly one solution, 2 = at least two. */
enum {
    SUDOKU_NO_SOLUTION = 0,
    SUDOKU_UNIQUE = 1,
    SUDOKU_MULTIPLE = 2
};

int sudoku_solve(const Sudoku *puzzle, Sudoku *solution);
#endif
