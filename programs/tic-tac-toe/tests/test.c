#include "../reference/game.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    uint8_t b[9]={0};
    assert(ttt_move(b,0,1)); assert(ttt_move(b,3,2));
    assert(ttt_move(b,1,1)); assert(ttt_move(b,4,2));
    assert(ttt_move(b,2,1)); assert(ttt_result(b)==1);
    assert(!ttt_move(b,5,2)); assert(!ttt_move(b,9,2));
    memset(b,0,sizeof b);
    { const uint8_t draw[9]={1,2,1,1,2,2,2,1,1}; memcpy(b,draw,9); }
    assert(ttt_result(b)==3);
    puts("Tic-Tac-Toe tests passed");
    return 0;
}
