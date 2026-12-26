#include "../reference/mines.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 Mines m;unsigned x,y;mines_init(&m,192168,4,4);assert(!m.mine[4][4]);
 for(y=0;y<9;y++)for(x=0;x<9;x++){unsigned n=0,dx,dy;if(m.mine[y][x])continue;
  for(dy=0;dy<9;dy++)for(dx=0;dx<9;dx++)if((dx!=x||dy!=y)&&m.mine[dy][dx]&&dx+1>=x&&dx<=x+1&&dy+1>=y&&dy<=y+1)n++;
  assert(m.adj[y][x]==n);
 }
 assert(mines_reveal(&m,4,4)==1);assert(!m.lost);
 puts("Minesweeper tests passed");return 0;
}
