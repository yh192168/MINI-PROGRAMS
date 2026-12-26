#include "../reference/pong.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    Pong p;
    pong_init(0);
    pong_step(0,0);
    pong_init(&p);
    assert(p.x==20&&p.y==10&&p.player_score==0);
    p.player_y=0;pong_step(&p,-1);assert(p.player_y==0);
    p.player_y=15;pong_step(&p,1);assert(p.player_y==15);
    p.x=20;p.y=1;p.dx=1;p.dy=-1;pong_step(&p,0);assert(p.dy==1&&p.y==2);
    pong_init(&p);p.y=0;p.cpu_y=7;pong_step(&p,0);assert(p.cpu_y==6);
    pong_step(&p,0);assert(p.cpu_y==6);
    p.x=3;p.y=p.player_y+2;p.dx=-1;p.dy=0;pong_step(&p,0);assert(p.dx==1);
    p.x=3;p.y=0;p.dx=-1;p.dy=0;p.player_y=10;pong_step(&p,0);
    assert(p.cpu_score==1&&p.x==20&&p.y==10);
    p.player_score=4;p.x=36;p.y=0;p.dx=1;p.dy=0;p.cpu_y=10;pong_step(&p,0);
    assert(p.player_score==5&&p.finished);
    {
        int y=p.player_y,x=p.x,score=p.player_score;
        pong_step(&p,-1);
        assert(p.player_y==y&&p.x==x&&p.player_score==score);
    }
    puts("Pong kernel tests: PASS");return 0;
}
