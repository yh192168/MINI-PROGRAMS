#include "fps.h"
static const char map[FPS_H][FPS_W+1]={
 "########",
 "#......#",
 "#.##...#",
 "#......#",
 "#...##.#",
 "#......#",
 "#......#",
 "########"
};
static const int vx[16]={0,98,181,237,256,237,181,98,0,-98,-181,-237,-256,-237,-181,-98};
static const int vy[16]={-256,-237,-181,-98,0,98,181,237,256,237,181,98,0,-98,-181,-237};
static const unsigned char tx[3]={5,5,2},ty[3]={1,5,6};
int fps_wall(int x,int y){return x<0||y<0||x>=FPS_W||y>=FPS_H||map[y][x]=='#';}
int fps_target_at(const Fps*g,int x,int y){
    int i;for(i=0;i<FPS_TARGETS;i++)if(g->active[i]&&x==tx[i]&&y==ty[i])return 1;
    return 0;
}
void fps_init(Fps*g){
    int i;g->x=1;g->y=1;g->dir=0;g->score=0;g->targets=FPS_TARGETS;
    for(i=0;i<FPS_TARGETS;i++)g->active[i]=1;
}
void fps_turn(Fps*g,int amount){g->dir=(g->dir+amount+16)&15;}
void fps_move(Fps*g,int amount){
    int sx=vx[g->dir]>64?1:vx[g->dir]<-64?-1:0;
    int sy=vy[g->dir]>64?1:vy[g->dir]<-64?-1:0;
    int x=g->x+sx*amount,y=g->y+sy*amount;
    if(!fps_wall(x,y)&&(!sx||!sy||(!fps_wall(g->x+sx,y)&&!fps_wall(x,g->y)))){
        g->x=x;g->y=y;
    }
}
int fps_flash(Fps*g){
    int x=g->x*256+128,y=g->y*256+128,i;
    for(i=0;i<192;i++){
        x+=vx[g->dir]/6;y+=vy[g->dir]/6;
        if(fps_wall(x>>8,y>>8))return 0;
        if(fps_target_at(g,x>>8,y>>8)){
            int j;for(j=0;j<FPS_TARGETS;j++)if(g->active[j]&&(x>>8)==tx[j]&&(y>>8)==ty[j]){
                g->active[j]=0;g->score++;g->targets--;return 1;
            }
        }
    }
    return 0;
}
int fps_done(const Fps*g){return g->targets==0;}
