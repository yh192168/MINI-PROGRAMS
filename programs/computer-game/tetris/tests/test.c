#include "../reference/tetris.h"
#include <assert.h>
#include <stdio.h>

static const unsigned short oracle_shape[7][4]={
    {0x0f00,0x2222,0x00f0,0x4444},{0x6600,0x6600,0x6600,0x6600},
    {0x0e40,0x4c40,0x4e00,0x4640},{0x06c0,0x8c40,0x6c00,0x4620},
    {0x0c60,0x4c80,0x0c60,0x4c80},{0x0e80,0x6440,0x2e00,0x4460},
    {0x02e0,0x44c0,0x0e00,0xc440}
};
static int oracle_fits(const Tetris*g,int p,int r,int x,int y){
    for(int b=0;b<4;b++)for(int a=0;a<4;a++)
        if(oracle_shape[p][r]&(0x8000u>>(b*4+a))){
            int xx=x+a,yy=y+b;
            if(xx<0||xx>=TW||yy>=TH)return 0;
            if(yy>=0){
#ifdef TETRIS_PACKED_BOARD
                if(g->board[yy]&(1u<<xx))return 0;
#else
                if(g->board[yy][xx])return 0;
#endif
            }
        }
    return 1;
}
static void compare_fits(void){
    Tetris g;
    tetris_init(&g);
    unsigned seed=0x192u;
    for(int y=0;y<TH;y++)for(int x=0;x<TW;x++){
        seed=seed*1664525u+1013904223u;
#ifdef TETRIS_PACKED_BOARD
        if(seed&0x80000000u)g.board[y]|=(unsigned short)(1u<<x);
#else
        if(seed&0x80000000u)g.board[y][x]=1;
#endif
    }
    for(int p=0;p<7;p++)for(int r=0;r<4;r++)
        for(int y=-3;y<=TH;y++)for(int x=-3;x<=TW;x++)
            assert(tetris_fits(&g,p,r,x,y)==oracle_fits(&g,p,r,x,y));
}
int main(void){
    Tetris g,gravity,top;
#ifdef TETRIS_PACKED_FAST_FITS
    compare_fits();
#endif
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
