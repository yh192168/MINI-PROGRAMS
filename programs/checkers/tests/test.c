#include "../reference/checkers.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 uint8_t b[8][8]={{0}};
 b[2][1]=1;
 assert(checkers_move(b,1,2,2,3)==1);
 assert(b[2][1]==0&&b[3][2]==1);
 b[2][1]=1;b[3][2]=2;b[3][2]=2;
 assert(checkers_move(b,1,2,3,4)==2);
 assert(b[2][1]==0&&b[3][2]==0&&b[4][3]==1);
 assert(!checkers_move(b,1,2,3,4));
 puts("Checkers move tests passed");return 0;
}
