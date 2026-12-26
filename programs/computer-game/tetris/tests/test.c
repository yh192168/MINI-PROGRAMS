#include "../reference/tetris.h"
#include <assert.h>
#include <stdio.h>
int main(void){Tetris g;tetris_init(&g);assert(g.level==1&&!g.over&&g.x==3&&g.y==-1);assert(tetris_fits(&g,g.piece,g.rotation,g.x,g.y));g.x=0;assert(!tetris_move(&g,-1));g.x=3;assert(tetris_move(&g,-1)&&g.x==2);assert(tetris_rotate(&g));g.y=16;assert(!tetris_fits(&g,g.piece,g.rotation,g.x,g.y+1));tetris_drop(&g);assert(g.piece>=0&&g.piece<7);for(int y=18;y<20;y++)for(int x=0;x<10;x++)g.board[y][x]=1;for(int y=18;y<20;y++)for(int x=4;x<6;x++)g.board[y][x]=0;g.piece=1;g.rotation=0;g.x=3;g.y=18;g.over=0;tetris_drop(&g);assert(g.lines==2&&g.score==300);puts("Tetris kernel tests: PASS");return 0;}
