#include "pong.h"
#define W 40
#define H 20
#define PH 5
#define WIN 5
static int clamp(int x,int lo,int hi){return x<lo?lo:x>hi?hi:x;}
void pong_init(Pong*p){
#ifndef PONG_TINY_PROFILE
    if(!p)return;
#endif
    p->x=W/2;p->y=H/2;p->dx=-1;p->dy=1;
    p->player_y=(H-PH)/2;p->cpu_y=(H-PH)/2;
    p->player_score=0;p->cpu_score=0;p->ai_phase=0;p->finished=0;
}
static void serve(Pong*p,int dir){p->x=W/2;p->y=H/2;p->dx=dir;p->dy=p->dy?-p->dy:1;}
void pong_step(Pong*p,int input){
#ifndef PONG_TINY_PROFILE
    if(!p)return;
#endif
    if(p->finished)return;
    p->player_y=clamp(p->player_y+(input<0?-1:input>0?1:0),0,H-PH);
    p->ai_phase^=1;
    if(p->ai_phase){
        int target=p->y-PH/2;
        if(p->cpu_y<target)p->cpu_y++;else if(p->cpu_y>target)p->cpu_y--;
        p->cpu_y=clamp(p->cpu_y,0,H-PH);
    }
    int nx=p->x+p->dx,ny=p->y+p->dy;
    if(ny<=0||ny>=H-1){p->dy=-p->dy;ny=p->y+p->dy;}
    if(p->dx<0&&nx<=2){
        if(ny>=p->player_y&&ny<p->player_y+PH){p->dx=1;p->dy=(ny<p->player_y+PH/2)?-1:1;nx=3;}
        else{p->cpu_score++;if(p->cpu_score>=WIN)p->finished=1;else serve(p,1);return;}
    }else if(p->dx>0&&nx>=W-3){
        if(ny>=p->cpu_y&&ny<p->cpu_y+PH){p->dx=-1;p->dy=(ny<p->cpu_y+PH/2)?-1:1;nx=W-4;}
        else{p->player_score++;if(p->player_score>=WIN)p->finished=1;else serve(p,-1);return;}
    }
#ifndef PONG_TINY_PROFILE
    if(p->player_score>=WIN||p->cpu_score>=WIN)p->finished=1;
#endif
    p->x=nx;p->y=ny;
}
