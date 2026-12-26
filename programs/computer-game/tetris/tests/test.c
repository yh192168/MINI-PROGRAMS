#include "../reference/tetris.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    Tetris g,gravity,top;
#ifndef TETRIS_TINY_PROFILE
    assert(!tetris_at(0,0,0));
    assert(!tetris_fits(0,0,0,0,0));
    tetris_init(0);
#endif
    tetris_init(&g);
    assert(g.level==1&&!g.over&&g.x==3&&g.y==-1);
    assert(tetris_fits(&g,g.piece,g.rotation,g.x,g.y));
    assert(tetris_at(&g,3,0));
#ifdef TETRIS_ROW_RENDER
    for(int row=0;row<TH;row++){
        unsigned mask=tetris_overlay_row(&g,row);
        for(int col=0;col<TW;col++)
            assert(!!(mask&(1u<<col))==!!tetris_at(&g,col,row));
    }
#endif
    assert(!tetris_at(&g,-1,0)&&!tetris_at(&g,0,TH));
#ifndef TETRIS_TINY_PROFILE
    assert(!tetris_fits(&g,7,0,0,0)&&!tetris_fits(&g,0,4,0,0));
#endif
    g.x=0;assert(!tetris_move(&g,-1));
    g.x=3;assert(tetris_move(&g,-1)&&g.x==2);
    assert(tetris_at(&g,2,0));
    assert(tetris_rotate(&g));
    g.y=16;assert(!tetris_fits(&g,g.piece,g.rotation,g.x,g.y+1));
    tetris_drop(&g);assert(g.piece==1);
#ifdef TETRIS_PACKED_BOARD
    for(int y=18;y<20;y++)g.board[y]=(1u<<TW)-1u;
    for(int y=18;y<20;y++)g.board[y]&=(unsigned short)~((1u<<4)|(1u<<5));
#else
    for(int y=18;y<20;y++)for(int x=0;x<10;x++)g.board[y][x]=1;
    for(int y=18;y<20;y++)for(int x=4;x<6;x++)g.board[y][x]=0;
#endif
    g.piece=1;g.rotation=0;g.x=3;g.y=18;g.over=0;
    tetris_drop(&g);assert(g.lines==2&&g.score==300);
    tetris_init(&gravity);
    assert(tetris_tick(&gravity)&&gravity.y==0);
    tetris_init(&top);
#ifdef TETRIS_PACKED_BOARD
    top.board[0]|=(unsigned short)(1u<<4);
#else
    top.board[0][4]=1;
#endif
    top.piece=0;top.rotation=1;top.x=3;top.y=16;
    tetris_drop(&top);assert(top.over);
    assert(!tetris_move(&top,1)&&!tetris_tick(&top));
    puts("Tetris kernel tests: PASS");return 0;
}
