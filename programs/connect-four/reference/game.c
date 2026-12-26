#include "game.h"
int c4_result(const uint8_t b[C4_ROWS][C4_COLS]) {
    unsigned y,x,dx,dy,n=0;
    for(y=0;y<C4_ROWS;y++) for(x=0;x<C4_COLS;x++) {
        unsigned p=b[y][x];
        if(!p) continue;
        n++;
        for(dy=0;dy<=1;dy++) for(dx=0;dx<=1;dx++) {
            int ex=(int)x+(int)dx*3, ey=(int)y+(int)dy*3;
            if(!dx&&!dy) continue;
            if(ex>=C4_COLS||ey>=C4_ROWS) continue;
            if(b[y+dy][x+dx]==p&&b[y+2*dy][x+2*dx]==p&&b[ey][ex]==p) return (int)p;
        }
        if(x>=3 && y<=C4_ROWS-4 &&
           b[y+1][x-1]==p && b[y+2][x-2]==p && b[y+3][x-3]==p) return (int)p;
    }
    return n==C4_ROWS*C4_COLS?3:0;
}
int c4_drop(uint8_t b[C4_ROWS][C4_COLS], unsigned col, uint8_t p) {
    int y;
    if(!b||col>=C4_COLS||p<1||p>2||c4_result(b)) return -1;
    for(y=0;y<C4_ROWS;y++) if(!b[y][col]) { b[y][col]=p; return y; }
    return -1;
}
