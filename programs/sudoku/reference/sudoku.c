#include "sudoku.h"

typedef struct {
    uint8_t cells[81];
    uint16_t row[9];
    uint16_t column[9];
    uint16_t box[9];
} SearchState;

#ifndef SUDOKU_FIRST_EMPTY
static unsigned count_bits(uint16_t value) {
    unsigned count = 0;
    while (value) {
        count += value & 1u;
        value >>= 1;
    }
    return count;
}
#endif

static void search(SearchState *state, Sudoku *first, unsigned *solutions) {
    unsigned best = 81;
    uint16_t choices = 0;

#ifdef SUDOKU_FIRST_EMPTY
    for (unsigned cell = 0; cell < 81; ++cell) {
        unsigned row, column, box;
        if (state->cells[cell]) continue;
        row = cell / 9;
        column = cell % 9;
        box = (row / 3) * 3 + column / 3;
        choices = (uint16_t)(0x3feu &
            ~(state->row[row] | state->column[column] | state->box[box]));
        if (!choices) return;
        best = cell;
        break;
    }
#else
    {
        unsigned fewest = 10;
        for (unsigned cell = 0; cell < 81; ++cell) {
            unsigned row, column, box, count;
            uint16_t available;
            if (state->cells[cell]) continue;
            row = cell / 9;
            column = cell % 9;
            box = (row / 3) * 3 + column / 3;
            available = (uint16_t)(0x3feu &
                ~(state->row[row] | state->column[column] | state->box[box]));
            count = count_bits(available);
            if (!count) return;
            if (count < fewest) {
                best = cell;
                fewest = count;
                choices = available;
                if (count == 1) break;
            }
        }
    }
#endif

    if (best == 81) {
        if (!*solutions) {
            for (unsigned i = 0; i < 81; ++i) first->cells[i] = state->cells[i];
        }
        ++*solutions;
        return;
    }

    {
        unsigned row = best / 9;
        unsigned column = best % 9;
        unsigned box = (row / 3) * 3 + column / 3;
        for (unsigned digit = 1; digit <= 9; ++digit) {
            uint16_t bit = (uint16_t)(1u << digit);
            if (!(choices & bit)) continue;
            state->cells[best] = (uint8_t)digit;
            state->row[row] |= bit;
            state->column[column] |= bit;
            state->box[box] |= bit;
            search(state, first, solutions);
            state->row[row] &= (uint16_t)~bit;
            state->column[column] &= (uint16_t)~bit;
            state->box[box] &= (uint16_t)~bit;
            state->cells[best] = 0;
            if (*solutions >= 2) return;
        }
    }
}

int sudoku_solve(const Sudoku *puzzle, Sudoku *solution) {
    SearchState state = {{0}, {0}, {0}, {0}};
    unsigned solutions = 0;

    if (!puzzle || !solution) return -1;
    for (unsigned i = 0; i < 81; ++i) {
        unsigned digit = puzzle->cells[i];
        unsigned row = i / 9;
        unsigned column = i % 9;
        unsigned box = (row / 3) * 3 + column / 3;
        uint16_t bit;
        if (digit > 9) return SUDOKU_NO_SOLUTION;
        state.cells[i] = (uint8_t)digit;
        if (!digit) continue;
        bit = (uint16_t)(1u << digit);
        if ((state.row[row] | state.column[column] | state.box[box]) & bit)
            return SUDOKU_NO_SOLUTION;
        state.row[row] |= bit;
        state.column[column] |= bit;
        state.box[box] |= bit;
    }

    for (unsigned i = 0; i < 81; ++i) solution->cells[i] = 0;
    search(&state, solution, &solutions);
    return solutions > 1 ? SUDOKU_MULTIPLE
         : solutions ? SUDOKU_UNIQUE : SUDOKU_NO_SOLUTION;
}
