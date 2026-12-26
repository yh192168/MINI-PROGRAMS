#include "../reference/breakout.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    Breakout b;
    breakout_init(&b);
    assert(b.lives==3);
    b.x=9;b.y=5;b.dx=0;b.dy=-1;
    breakout_step(&b,0);
    assert(b.score==1);
    b.x=20;b.y=21;b.dx=0;b.dy=1;b.paddle=0;
    breakout_step(&b,0);
    assert(b.lives==2&&!b.over);
    puts("Breakout tests passed");return 0;
}
