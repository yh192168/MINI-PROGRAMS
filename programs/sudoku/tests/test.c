#include "../reference/sudoku.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    uint8_t g[9][9]={
      {5,3,0,0,7,0,0,0,0},{6,0,0,1,9,5,0,0,0},{0,9,8,0,0,0,0,6,0},
      {8,0,0,0,6,0,0,0,3},{4,0,0,8,0,3,0,0,1},{7,0,0,0,2,0,0,0,6},
      {0,6,0,0,0,0,2,8,0},{0,0,0,4,1,9,0,0,5},{0,0,0,0,8,0,0,7,9}
    };
    assert(sudoku_valid((const uint8_t (*)[9])g));
    assert(sudoku_solve(g));
    assert(sudoku_valid((const uint8_t (*)[9])g));
    assert(g[0][2]==4&&g[8][0]==3);
    g[0][0]=g[0][1];
    assert(!sudoku_valid((const uint8_t (*)[9])g));
    puts("Sudoku tests passed");
    return 0;
}
