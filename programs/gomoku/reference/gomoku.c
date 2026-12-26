#include "gomoku.h"
int gomoku_result(const uint8_t b[15][15]) {
    static const int dx[4]={1,0,1,1},dy[4]={0,1,1,-1};
    unsigned y,x,d,n=0;
    for(y=0;y<15;y++)for(x=0;x<15;x++)if(b[y][x]){
        unsigned p=b[y][x];
        n++;
        for(d=0;d<4;d++){
            int ex=(int)x+dx[d]*4,ey=(int)y+dy[d]*4;
            if(ex<0||ex>=15||ey<0||ey>=15)continue;
            if(b[y+dy[d]][x+dx[d]]==p&&b[y+2*dy[d]][x+2*dx[d]]==p&&
               b[y+3*dy[d]][x+3*dx[d]]==p&&b[ey][ex]==p)return (int)p;
        }
    }
    return n==225?3:0;
}
int gomoku_move(uint8_t b[15][15],unsigned x,unsigned y,uint8_t p){
    if(!b||x>=15||y>=15||p<1||p>2||b[y][x]||gomoku_result((const uint8_t (*)[15])b))return 0;
    b[y][x]=p;return 1;
}
