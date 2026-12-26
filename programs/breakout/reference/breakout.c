#include "breakout.h"
#include <string.h>
void breakout_init(Breakout *b) {
    memset(b,0,sizeof *b);
    memset(b->bricks,1,sizeof b->bricks);
    b->x=20;b->y=18;b->dx=1;b->dy=-1;b->paddle=18;b->lives=3;
}
void breakout_step(Breakout *b,int pd) {
    int nx,ny;
    if(!b||b->over)return;
    b->paddle+=pd;
    if(b->paddle<1)b->paddle=1;
    if(b->paddle>35)b->paddle=35;
    nx=b->x+b->dx;ny=b->y+b->dy;
    if(nx<0||nx>=40){b->dx=-b->dx;nx=b->x+b->dx;}
    if(ny<0){b->dy=1;ny=b->y+1;}
    if(ny<5&&nx>=5&&nx<35&&b->bricks[ny][(nx-5)/3]){
        b->bricks[ny][(nx-5)/3]=0;b->score++;b->dy=-b->dy;ny=b->y+b->dy;
    }
    if(ny>=22&&b->dy>0){
        if(nx>=b->paddle&&nx<b->paddle+5){b->dy=-1;ny=b->y-1;}
        else {
            if(--b->lives<=0)b->over=1;
            b->x=20;b->y=18;b->dx=1;b->dy=-1;return;
        }
    }
    b->x=nx;b->y=ny;
}
