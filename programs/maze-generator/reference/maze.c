#include "maze.h"
#include <string.h>
static unsigned rnd(unsigned *s) { *s^=*s<<13; *s^=*s>>17; *s^=*s<<5; return *s; }
void maze_generate(char g[MAZE_SIZE][MAZE_SIZE], unsigned seed) {
    unsigned char sx[121],sy[121];
    unsigned top=0,state=seed?seed:1;
    unsigned char seen[11][11]={{0}};
    int x=0,y=0,dx[4]={0,1,0,-1},dy[4]={-1,0,1,0};
    memset(g,'#',MAZE_SIZE*MAZE_SIZE);
    sx[0]=sy[0]=0;seen[0][0]=1;g[1][1]=' ';
    for(;;) {
        unsigned choices[4],count=0,k;
        for(k=0;k<4;k++) {
            int nx=x+dx[k],ny=y+dy[k];
            if(nx>=0&&nx<11&&ny>=0&&ny<11&&!seen[ny][nx]) choices[count++]=k;
        }
        if(count) {
            unsigned d=choices[rnd(&state)%count];
            int nx=x+dx[d],ny=y+dy[d];
            g[1+2*y+dy[d]][1+2*x+dx[d]]=' ';
            g[1+2*ny][1+2*nx]=' ';
            seen[ny][nx]=1;
            ++top;sx[top]=(unsigned char)nx;sy[top]=(unsigned char)ny;
            x=nx;y=ny;
        } else {
            if(!top) break;
            --top;x=sx[top];y=sy[top];
        }
    }
    g[1][1]='S';g[21][21]='E';
}
