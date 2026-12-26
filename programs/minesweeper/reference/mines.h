#ifndef MINI_MINES_H
#define MINI_MINES_H
enum { MINE_W=9,MINE_H=9,MINE_COUNT=10 };
typedef struct { unsigned char mine[9][9],adj[9][9],open[9][9];int lost,won;unsigned rng; } Mines;
void mines_init(Mines *m,unsigned seed,unsigned safe_x,unsigned safe_y);
int mines_reveal(Mines *m,unsigned x,unsigned y);
#endif
