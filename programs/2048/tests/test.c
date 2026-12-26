#include "../reference/game.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 Game2048 g={0};g.cell[0][0]=2;g.cell[0][1]=2;g.cell[0][2]=2;g.cell[0][3]=2;
 assert(game2048_move(&g,G2048_LEFT));assert(g.cell[0][0]==4&&g.cell[0][1]==4);
 assert(g.score==8);assert(game2048_move(&g,G2048_LEFT));assert(g.cell[0][0]==8&&g.score==16);
 assert(!game2048_move(&g,G2048_LEFT));
 g.cell[1][0]=2;g.cell[2][0]=2;assert(game2048_move(&g,G2048_UP));
 assert(g.cell[0][0]==4&&g.cell[1][0]==0);
 puts("2048 tests passed");return 0;
}
