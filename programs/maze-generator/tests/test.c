#include "../reference/maze.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    char g[MAZE_SIZE][MAZE_SIZE];
    unsigned char seen[MAZE_SIZE][MAZE_SIZE]={{0}};
    int qx[MAZE_SIZE*MAZE_SIZE],qy[MAZE_SIZE*MAZE_SIZE],head=0,tail=0;
    int dx[4]={0,1,0,-1},dy[4]={-1,0,1,0},i,reachable=0,passages=0,y,x;
    maze_generate(g,192168);
    assert(g[1][1]=='S'&&g[19][19]=='E');
    for(y=0;y<MAZE_SIZE;y++) for(x=0;x<MAZE_SIZE;x++) passages+=(g[y][x]!='#');
    assert(passages==241);
    qx[tail]=1;qy[tail++]=1;seen[1][1]=1;
    while(head<tail) {
        int cx=qx[head],cy=qy[head++];
        reachable++;
        for(i=0;i<4;i++) {
            int nx=cx+dx[i],ny=cy+dy[i];
            if(nx>=1&&nx<20&&ny>=1&&ny<20&&!seen[ny][nx]&&g[ny][nx]!='#') {
                seen[ny][nx]=1;qx[tail]=nx;qy[tail++]=ny;
            }
        }
    }
    assert(reachable==241);
    puts("Maze generator tests passed");
    return 0;
}
