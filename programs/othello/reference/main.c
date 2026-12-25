#include "othello.h"
#include <stdio.h>
#include <string.h>
int main(void){
    char board[66],side[8];OthelloPosition p={0,0,0};
    if(scanf("%65s %7s",board,side)!=2||strlen(board)!=64||
       (strcmp(side,"X")&&strcmp(side,"O")))return 2;
    for(unsigned i=0;i<64;i++){
        uint64_t b=UINT64_C(1)<<i;
        if(board[i]=='X')p.black|=b;
        else if(board[i]=='O')p.white|=b;
        else if(board[i]!='.')return 2;
    }
    p.turn=(uint8_t)(side[0]=='O');
    if(othello_game_over(&p)){puts("END");return 0;}
    int m=othello_first_move(&p);
    if(m<0){puts("PASS");return 0;}
    printf("%c%u\n",'a'+m%8,8-m/8);return 0;
}
