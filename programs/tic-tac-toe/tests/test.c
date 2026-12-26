#include "../reference/tic_tac_toe.h"
#include <assert.h>
#include <stdio.h>
static void move(TicTacToe*p,unsigned s){assert(ttt_play(p,s));}
int main(void){
    TicTacToe p;
    ttt_start(0);assert(ttt_status(0)==TTT_INVALID&&ttt_first_move(0)==-2);
    ttt_start(&p);assert(ttt_status(&p)==TTT_ONGOING);
    assert(ttt_legal_moves(&p)==0x1ff&&ttt_first_move(&p)==0);
    assert(!ttt_play(&p,9));
    move(&p,0);assert(p.turn==1&&!ttt_play(&p,0));
    move(&p,3);move(&p,1);move(&p,4);move(&p,2);
    assert(ttt_status(&p)==TTT_X_WINS&&ttt_first_move(&p)==-1&&!ttt_legal_moves(&p));
    ttt_start(&p);move(&p,0);move(&p,3);move(&p,1);move(&p,4);move(&p,8);move(&p,5);
    assert(ttt_status(&p)==TTT_O_WINS);
    ttt_start(&p);move(&p,0);move(&p,1);move(&p,2);move(&p,4);move(&p,3);move(&p,5);move(&p,7);move(&p,6);move(&p,8);
    assert(ttt_status(&p)==TTT_DRAW&&ttt_first_move(&p)==-1);
    p.x|=1u<<9;assert(ttt_status(&p)==TTT_INVALID);
    p.x=1;p.o=1;p.turn=0;assert(ttt_status(&p)==TTT_INVALID);
    p.x=(1u<<0)|(1u<<1)|(1u<<2);p.o=(1u<<3)|(1u<<4)|(1u<<5);p.turn=0;
    assert(ttt_status(&p)==TTT_INVALID); /* both sides cannot win */
    puts("Tic-Tac-Toe reference tests: PASS");return 0;
}
