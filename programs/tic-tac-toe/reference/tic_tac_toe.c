#include "tic_tac_toe.h"
#define BOARD_MASK 0x01ffu
static const uint16_t wins[8]={0x0007,0x0038,0x01c0,0x0049,0x0092,0x0124,0x0111,0x0054};
static int has_win(uint16_t b){for(unsigned i=0;i<8;i++)if((b&wins[i])==wins[i])return 1;return 0;}
void ttt_start(TicTacToe*p){if(!p)return;p->x=0;p->o=0;p->turn=0;}
int ttt_status(const TicTacToe*p){
    int xw,ow;
    if(!p||(p->turn>1)||((p->x|p->o)&~BOARD_MASK)||(p->x&p->o))return TTT_INVALID;
    xw=has_win(p->x);ow=has_win(p->o);
    if(xw&&ow)return TTT_INVALID;
    if(xw)return TTT_X_WINS;
    if(ow)return TTT_O_WINS;
    return ((p->x|p->o)==BOARD_MASK)?TTT_DRAW:TTT_ONGOING;
}
uint16_t ttt_legal_moves(const TicTacToe*p){
    if(ttt_status(p)!=TTT_ONGOING)return 0;
    return (uint16_t)(BOARD_MASK&~(p->x|p->o));
}
int ttt_play(TicTacToe*p,unsigned square){
    uint16_t bit;
    if(square>=9||ttt_status(p)!=TTT_ONGOING)return 0;
    bit=(uint16_t)(1u<<square);
    if((p->x|p->o)&bit)return 0;
    if(p->turn==0)p->x|=bit;else p->o|=bit;
    p->turn^=1u;return 1;
}
int ttt_first_move(const TicTacToe*p){
    uint16_t m;
    int status=ttt_status(p);
    if(status==TTT_INVALID)return -2;
    if(status!=TTT_ONGOING)return -1;
    m=ttt_legal_moves(p);
    for(int i=0;i<9;i++)if(m&(1u<<i))return i;
    return -1;
}
