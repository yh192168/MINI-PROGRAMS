#include "../reference/game.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    uint8_t b[C4_ROWS][C4_COLS]={{0}};
    assert(c4_drop(b,0,1)==0); assert(c4_drop(b,1,1)==0);
    assert(c4_drop(b,2,1)==0); assert(c4_drop(b,3,1)==0);
    assert(c4_result(b)==1);
    assert(c4_drop(b,7,2)==-1);
    memset(b,0,sizeof b);
    b[0][0]=2;b[1][1]=2;b[2][2]=2;b[3][3]=2;
    assert(c4_result(b)==2);
    puts("Connect Four tests passed");
    return 0;
}
