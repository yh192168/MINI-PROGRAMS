#include "sudoku.h"
int sudoku_valid(const uint8_t g[9][9]) {
    int y,x,k,by,bx;
    for(y=0;y<9;y++) for(x=0;x<9;x++) if(g[y][x]) {
        for(k=x+1;k<9;k++) if(g[y][k]==g[y][x]) return 0;
        for(k=y+1;k<9;k++) if(g[k][x]==g[y][x]) return 0;
        for(by=(y/3)*3;by<(y/3)*3+3;by++)
            for(bx=(x/3)*3;bx<(x/3)*3+3;bx++)
                if((by!=y||bx!=x)&&g[by][bx]==g[y][x]) return 0;
    }
    return 1;
}
int sudoku_solve(uint8_t g[9][9]) {
    int y,x,n;
    if(!sudoku_valid((const uint8_t (*)[9])g)) return 0;
    for(y=0;y<9;y++) for(x=0;x<9;x++) if(!g[y][x]) {
        for(n=1;n<=9;n++) {
            g[y][x]=(uint8_t)n;
            if(sudoku_valid((const uint8_t (*)[9])g)&&sudoku_solve(g)) return 1;
        }
        g[y][x]=0;
        return 0;
    }
    return 1;
}
