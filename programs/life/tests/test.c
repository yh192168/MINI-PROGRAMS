#include "../reference/life.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    unsigned char b[LIFE_H][LIFE_W]={{0}};
    b[5][5]=b[5][6]=b[5][7]=1;
    life_step(b);
    assert(b[4][6]&&b[5][6]&&b[6][6]);
    assert(!b[5][5]&&!b[5][7]);
    life_step(b);
    assert(b[5][5]&&b[5][6]&&b[5][7]);
    memset(b,0,sizeof b);
    b[1][1]=b[1][2]=b[2][1]=b[2][2]=1;
    life_step(b);
    assert(b[1][1]&&b[1][2]&&b[2][1]&&b[2][2]);
    puts("Game of Life tests passed");
    return 0;
}
