#include "fps.h"
#include <stdio.h>
static const int vx[16]={0,98,181,237,256,237,181,98,0,-98,-181,-237,-256,-237,-181,-98};
static const int vy[16]={-256,-237,-181,-98,0,98,181,237,256,237,181,98,0,-98,-181,-237};
static void draw(const Fps*g){
    int x,y,col;
    char screen[12][33];
    for(y=0;y<12;y++)for(x=0;x<32;x++)screen[y][x]=' ';
    for(col=0;col<32;col++){
        int d=(g->dir+(col-16)/4+16)&15;
        int px=g->x*256+128,py=g->y*256+128,step=0,hit=0,h;
        for(step=1;step<192;step++){
            px+=vx[d]/16;py+=vy[d]/16;
            if(fps_wall(px>>8,py>>8))break;
            if(fps_target_at(g,px>>8,py>>8)){hit=1;break;}
        }
        h=1536/(step+24);if(h>12)h=12;
        for(y=(12-h)/2;y<(12+h)/2;y++)screen[y][col]=hit?'o':step<48?'#':step<96?'|':'.';
    }
    printf("\033[H");
    for(y=0;y<12;y++){for(x=0;x<32;x++)putchar(screen[y][x]);putchar('\n');}
    printf("LIGHT MAZE  score:%d/3  pos:%d,%d\n",g->score,g->x,g->y);
    puts("W/S move  A/D turn  F flash  Q quit");
}
int main(void){
    Fps g;char line[16];int c;
    fps_init(&g);
    for(;;){
        printf("\033[2J");
        draw(&g);
        if(fps_done(&g)){puts("All light-orbs found. Complete!");break;}
        if(!fgets(line,sizeof line,stdin))break;
        c=line[0];
        if(c=='q'||c=='Q')break;
        if(c=='w'||c=='W')fps_move(&g,1);
        if(c=='s'||c=='S')fps_move(&g,-1);
        if(c=='a'||c=='A')fps_turn(&g,-2);
        if(c=='d'||c=='D')fps_turn(&g,2);
        if(c=='f'||c=='F')fps_flash(&g);
    }
    return 0;
}
