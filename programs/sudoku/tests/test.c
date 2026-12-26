#include "../reference/sudoku.h"
#include <assert.h>
#include <stdio.h>

static const uint8_t puzzle[81] = {
    5,3,0,0,7,0,0,0,0,
    6,0,0,1,9,5,0,0,0,
    0,9,8,0,0,0,0,6,0,
    8,0,0,0,6,0,0,0,3,
    4,0,0,8,0,3,0,0,1,
    7,0,0,0,2,0,0,0,6,
    0,6,0,0,0,0,2,8,0,
    0,0,0,4,1,9,0,0,5,
    0,0,0,0,8,0,0,7,9
};
static const uint8_t hard_puzzle[81] = {
    1,0,0,0,0,7,0,9,0,
    0,3,0,0,2,0,0,0,8,
    0,0,9,6,0,0,5,0,0,
    0,0,5,3,0,0,9,0,0,
    0,1,0,0,8,0,0,0,2,
    6,0,0,0,0,4,0,0,0,
    3,0,0,0,0,0,0,1,0,
    0,4,0,0,0,0,0,0,7,
    0,0,7,0,0,0,3,0,0
};
static const uint8_t solved[81] = {
    5,3,4,6,7,8,9,1,2,
    6,7,2,1,9,5,3,4,8,
    1,9,8,3,4,2,5,6,7,
    8,5,9,7,6,1,4,2,3,
    4,2,6,8,5,3,7,9,1,
    7,1,3,9,2,4,8,5,6,
    9,6,1,5,3,7,2,8,4,
    2,8,7,4,1,9,6,3,5,
    3,4,5,2,8,6,1,7,9
};

static void verify(const Sudoku *s) {
    for (unsigned r = 0; r < 9; ++r) {
        unsigned row = 0, col = 0;
        for (unsigned c = 0; c < 9; ++c) {
            unsigned a = s->cells[r * 9 + c];
            unsigned b = s->cells[c * 9 + r];
            assert(a >= 1 && a <= 9);
            assert(b >= 1 && b <= 9);
            row |= 1u << a;
            col |= 1u << b;
        }
        assert(row == 0x3fe && col == 0x3fe);
    }
    for (unsigned br = 0; br < 3; ++br)
        for (unsigned bc = 0; bc < 3; ++bc) {
            unsigned mask = 0;
            for (unsigned r = 0; r < 3; ++r)
                for (unsigned c = 0; c < 3; ++c) {
                    unsigned v = s->cells[(br * 3 + r) * 9 + bc * 3 + c];
                    mask |= 1u << v;
                }
            assert(mask == 0x3fe);
        }
}

int main(void) {
    Sudoku in, out;
    assert(sudoku_solve(0, &out) == -1);
    assert(sudoku_solve(&in, 0) == -1);

    for (unsigned i = 0; i < 81; ++i) in.cells[i] = puzzle[i];
    assert(sudoku_solve(&in, &out) == SUDOKU_UNIQUE);
    verify(&out);
    for (unsigned i = 0; i < 81; ++i) {
        assert(out.cells[i] == solved[i]);
        if (in.cells[i]) assert(in.cells[i] == out.cells[i]);
    }

    /* Sparse hard puzzle exercises backtracking beyond the easy fixture. */
    for (unsigned i = 0; i < 81; ++i) in.cells[i] = hard_puzzle[i];
    assert(sudoku_solve(&in, &out) == SUDOKU_UNIQUE);
    verify(&out);
    for (unsigned i = 0; i < 81; ++i)
        if (in.cells[i]) assert(in.cells[i] == out.cells[i]);

    /* An empty grid has multiple solutions; only the first is retained. */
    for (unsigned i = 0; i < 81; ++i) in.cells[i] = 0;
    assert(sudoku_solve(&in, &out) == SUDOKU_MULTIPLE);
    verify(&out);

    /* Duplicate givens are rejected. */
    in.cells[0] = 1;
    in.cells[1] = 1;
    assert(sudoku_solve(&in, &out) == SUDOKU_NO_SOLUTION);

    /* Values outside the 0..9 input alphabet are rejected. */
    for (unsigned i = 0; i < 81; ++i) in.cells[i] = 0;
    in.cells[80] = 10;
    assert(sudoku_solve(&in, &out) == SUDOKU_NO_SOLUTION);

    /* Locally valid clues that leave the first cell with no candidate. */
    for (unsigned i = 0; i < 81; ++i) in.cells[i] = 0;
    for (unsigned c = 1; c < 9; ++c) in.cells[c] = (uint8_t)c;
    in.cells[9] = 3; in.cells[18] = 4; in.cells[27] = 2;
    in.cells[36] = 5; in.cells[45] = 6; in.cells[54] = 7;
    in.cells[63] = 8; in.cells[72] = 9;
    assert(sudoku_solve(&in, &out) == SUDOKU_NO_SOLUTION);

    puts("Sudoku reference tests: PASS");
    return 0;
}
