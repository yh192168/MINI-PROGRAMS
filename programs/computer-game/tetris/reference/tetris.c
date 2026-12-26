#include "tetris.h"
#ifndef TETRIS_TINY_PROFILE
#include <string.h>
#endif
static const unsigned short shape[7][4]={
 {0x0f00,0x2222,0x00f0,0x4444},{0x6600,0x6600,0x6600,0x6600},
 {0x0e40,0x4c40,0x4e00,0x4640},{0x06c0,0x8c40,0x6c00,0x4620},
 {0x0c60,0x4c80,0x0c60,0x4c80},{0x0e80,0x6440,0x2e00,0x4460},
 {0x02e0,0x44c0,0x0e00,0xc440}
};
static int cell(int p,int r,int x,int y){
#ifdef TETRIS_TINY_PROFILE
    return !!(shape[p][r]&(0x8000u>>(y*4+x)));
#else
    return !!(shape[p][r&3]&(0x8000u>>(y*4+x)));
#endif
}

#ifdef TETRIS_ROW_RENDER
unsigned tetris_overlay_row(const Tetris*g,int y){
    int row=y-g->y;
    unsigned bits,mask=0;
    if(row<0||row>3)return 0;
    bits=(shape[g->piece][g->rotation]>>(12-row*4))&15u;
    for(int x=0;x<4;x++)if(bits&(8u>>x)){
        int px=g->x+x;
        if(px>=0&&px<TW)mask|=1u<<px;
    }
    return mask;
}
#endif
int tetris_at(const Tetris*g,int x,int y){
    int a,b;
#ifndef TETRIS_TINY_PROFILE
    if(!g||x<0||x>=TW||y<0||y>=TH||g->piece<0||g->piece>=7||g->rotation<0||g->rotation>3)return 0;
#endif
    a=x-g->x;b=y-g->y;
    return a>=0&&a<4&&b>=0&&b<4&&cell(g->piece,g->rotation,a,b);
}
int tetris_fits(const Tetris*g,int p,int r,int x,int y){
    int a,b;
#ifndef TETRIS_TINY_PROFILE
    if(!g||p<0||p>=7||r<0||r>3)return 0;
#endif
#if defined(TETRIS_PACKED_BOARD) && defined(TETRIS_PACKED_FAST_FITS)
    if(x>=0&&x<=TW-4){
        for(b=0;b<4;b++){
            unsigned row=(shape[p][r]>>(12-b*4))&15u;
            row=((row&1u)<<3)|((row&2u)<<1)|((row&4u)>>1)|((row&8u)>>3);
            int yy=y+b;
            if(row){
                if(yy>=TH)return 0;
                if(yy>=0&&(g->board[yy]&(row<<x)))return 0;
            }
        }
        return 1;
    }
#endif
    for(b=0;b<4;b++)for(a=0;a<4;a++)if(cell(p,r,a,b)){
        int xx=x+a,yy=y+b;
        if(xx<0||xx>=TW||yy>=TH)return 0;
#ifdef TETRIS_PACKED_BOARD
        if(yy>=0&&(g->board[yy]&(1u<<xx)))return 0;
#else
        if(yy>=0&&g->board[yy][xx])return 0;
#endif
    }
    return 1;
}
static void spawn(Tetris*g){
    if(++g->piece==7)g->piece=0;
    g->rotation=0;g->x=3;g->y=-1;
    if(!tetris_fits(g,g->piece,0,g->x,g->y))g->over=1;
}
void tetris_init(Tetris*g){
#ifndef TETRIS_TINY_PROFILE
    if(!g)return;
    memset(g,0,sizeof *g);
#else
    for(unsigned i=0;i<sizeof *g;i++)((unsigned char*)g)[i]=0;
#endif
    g->piece=6;g->level=1;spawn(g);
}
static void lock_piece(Tetris*g){
    int a,b,cleared=0;
    for(b=0;b<4;b++)for(a=0;a<4;a++)if(cell(g->piece,g->rotation,a,b)){
        int x=g->x+a,y=g->y+b;
        if(y<0){g->over=1;return;}
#ifdef TETRIS_PACKED_BOARD
        g->board[y]|=(unsigned short)(1u<<x);
#else
        g->board[y][x]=(unsigned char)(g->piece+1);
#endif
    }
    for(b=TH-1;b>=0;b--){
#ifdef TETRIS_PACKED_BOARD
        if(g->board[b]==((1u<<TW)-1u)){
#else
        for(a=0;a<TW&&g->board[b][a];a++);
        if(a==TW){
#endif
            int y;cleared++;
#ifdef TETRIS_PACKED_BOARD
            for(y=b;y>0;y--)g->board[y]=g->board[y-1];
            g->board[0]=0;
#elif defined(TETRIS_TINY_PROFILE)
            for(y=b;y>0;y--)
                for(a=0;a<TW;a++)g->board[y][a]=g->board[y-1][a];
            for(a=0;a<TW;a++)g->board[0][a]=0;
#else
            for(y=b;y>0;y--)memcpy(g->board[y],g->board[y-1],TW);
            memset(g->board[0],0,TW);
#endif
            b++;
        }
    }
    if(cleared){
        static const int points[]={0,100,300,500,800};
        g->lines+=cleared;g->score+=points[cleared>4?4:cleared]*g->level;
        g->level=1+g->lines/10;
    }
    spawn(g);
}
int tetris_move(Tetris*g,int dx){
#ifndef TETRIS_TINY_PROFILE
    if(!g)return 0;
#endif
    if(g->over||!tetris_fits(g,g->piece,g->rotation,g->x+dx,g->y))return 0;
    g->x+=dx;return 1;
}
int tetris_rotate(Tetris*g){
    int r,k;static const int kick[]={0,-1,1,-2,2};
#ifndef TETRIS_TINY_PROFILE
    if(!g)return 0;
#endif
    if(g->over)return 0;
    r=(g->rotation+1)&3;
    for(k=0;k<5;k++)if(tetris_fits(g,g->piece,r,g->x+kick[k],g->y)){
        g->rotation=r;g->x+=kick[k];return 1;
    }
    return 0;
}
int tetris_drop(Tetris*g){
    int n=0;
#ifndef TETRIS_TINY_PROFILE
    if(!g)return 0;
#endif
    if(g->over)return 0;
    while(tetris_fits(g,g->piece,g->rotation,g->x,g->y+1)){g->y++;n++;}
    lock_piece(g);return n;
}
int tetris_tick(Tetris*g){
#ifndef TETRIS_TINY_PROFILE
    if(!g)return 0;
#endif
    if(g->over)return 0;
    if(tetris_fits(g,g->piece,g->rotation,g->x,g->y+1)){g->y++;return 1;}
    lock_piece(g);return 0;
}
