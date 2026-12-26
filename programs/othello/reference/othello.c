#include "othello.h"
static uint64_t bit(unsigned s){return UINT64_C(1)<<s;}
static uint64_t discs(const OthelloPosition*p,unsigned side){return !p||side>1?0:side?p->white:p->black;}
static uint64_t flips_for(const OthelloPosition*p,unsigned side,unsigned sq){
    static const int dr[8]={-1,-1,-1,0,0,1,1,1};
    static const int dc[8]={-1,0,1,-1,1,-1,0,1};
    uint64_t flips=0,own,other;
    int r0,c0;
    if(!p||side>1||sq>=64)return 0;
    own=discs(p,side);other=discs(p,side^1u);
    r0=(int)(sq/8);c0=(int)(sq%8);
    if((p->black|p->white)&bit(sq))return 0;
    for(unsigned d=0;d<8;d++){
        int r=r0+dr[d],c=c0+dc[d];uint64_t line=0;
        while(r>=0&&r<8&&c>=0&&c<8){
            unsigned t=(unsigned)(r*8+c);
            if(other&bit(t))line|=bit(t);
            else{if(line&&(own&bit(t)))flips|=line;break;}
            r+=dr[d];c+=dc[d];
        }
    }
    return flips;
}
void othello_start(OthelloPosition*p){if(!p)return;p->black=bit(36)|bit(27);p->white=bit(35)|bit(28);p->turn=0;}
uint64_t othello_legal_moves(const OthelloPosition*p,uint8_t side){
    uint64_t out=0,empty;
    if(!p||side>1)return 0;
    empty=~(p->black|p->white);
    for(unsigned s=0;s<64;s++)if((empty&bit(s))&&flips_for(p,side,s))out|=bit(s);
    return out;
}
int othello_play(OthelloPosition*p,unsigned square){
    uint64_t flips;
    if(!p||p->turn>1||square>=64)return 0;
    flips=flips_for(p,p->turn,square);if(!flips)return 0;
    if(p->turn==0){p->black|=flips|bit(square);p->white&=~flips;}
    else{p->white|=flips|bit(square);p->black&=~flips;}
    p->turn^=1u;return 1;
}
int othello_pass(OthelloPosition*p){
    if(!p||p->turn>1||othello_legal_moves(p,p->turn))return 0;
    if(!othello_legal_moves(p,p->turn^1u))return 0;
    p->turn^=1u;return 1;
}
int othello_game_over(const OthelloPosition*p){return !p||(!othello_legal_moves(p,0)&&!othello_legal_moves(p,1));}
int othello_first_move(const OthelloPosition*p){
    uint64_t m;
    if(!p||p->turn>1)return -1;
    m=othello_legal_moves(p,p->turn);
    for(unsigned s=0;s<64;s++)if(m&bit(s))return (int)s;
    return -1;
}
unsigned othello_count(const OthelloPosition*p,uint8_t side){
    uint64_t x;unsigned n=0;
    if(!p||side>1)return 0;
    x=discs(p,side);while(x){x&=x-1;n++;}return n;
}
