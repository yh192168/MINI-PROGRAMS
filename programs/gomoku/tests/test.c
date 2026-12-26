#include "../reference/gomoku.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 uint8_t b[15][15]={{0}};
 unsigned i;
 for(i=0;i<5;i++)assert(gomoku_move(b,i,7,1));
 assert(gomoku_result((const uint8_t (*)[15])b)==1);
 assert(!gomoku_move(b,4,7,2));
 memset(b,0,sizeof b);
 for(i=0;i<5;i++)b[i][i]=2;
 assert(gomoku_result((const uint8_t (*)[15])b)==2);
 puts("Gomoku tests passed");return 0;
}
