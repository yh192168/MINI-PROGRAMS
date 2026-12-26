#include "mines.h"
static unsigned rnd(unsigned *s){*s^=*s<<13;*s^=*s>>17;*s^=*s<<5;return *s;}
void mines_init(Mines *m,unsigned seed,unsigned sx,unsigned sy){
 unsigned placed=0,x,y,dx,dy;
 *m=(Mines){0};m->rng=seed?seed:1;
 while(placed<MINE_COUNT){x=rnd(&m->rng)%9;y=rnd(&m->rng)%9;if((x==sx&&y==sy)||m->mine[y][x])continue;m->mine[y][x]=1;placed++;}
 for(y=0;y<9;y++)for(x=0;x<9;x++)if(!m->mine[y][x]){
  unsigned n=0;for(dy=0;dy<9;dy++)for(dx=0;dx<9;dx++)
   if((dx!=x||dy!=y)&&m->mine[dy][dx]&&dx+1>=x&&dx<=x+1&&dy+1>=y&&dy<=y+1)n++;
  m->adj[y][x]=(unsigned char)n;
 }
}
int mines_reveal(Mines *m,unsigned x,unsigned y){
 unsigned i,j,opened=0;if(!m||x>=9||y>=9||m->open[y][x]||m->lost)return 0;
 m->open[y][x]=1;if(m->mine[y][x]){m->lost=1;return -1;}
 for(i=0;i<9;i++)for(j=0;j<9;j++)opened+=m->open[i][j]&&!m->mine[i][j];
 m->won=(opened==71);return 1;
}
