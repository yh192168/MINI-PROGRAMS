#include "connect_four.h"
#define BOARD_MASK ((UINT64_C(1)<<49)-1)
static unsigned count_bits(uint64_t x){unsigned n=0;while(x){x&=x-1;n++;}return n;}
static int has_four(uint64_t b){
    static const unsigned shift[4]={1,6,7,8};
    for(unsigned i=0;i<4;i++){uint64_t q=b&(b>>shift[i]);if(q&(q>>(2*shift[i])))return 1;}
    return 0;
}
static int valid(const ConnectFourPosition*p){
    uint64_t occ;
    if(!p||p->turn>1||((p->x|p->o)&~BOARD_MASK)||(p->x&p->o))return 0;
    occ=p->x|p->o;
    for(unsigned c=0;c<7;c++){
        unsigned col=(unsigned)((occ>>(c*7))&0x7fu);
        if(col&0x40u)return 0;
        if(col&(col+1u))return 0;
    }
    return 1;
}
void cf_start(ConnectFourPosition*p){if(!p)return;p->x=0;p->o=0;p->turn=0;}
int cf_status(const ConnectFourPosition*p){
    int xw,ow;
    if(!valid(p))return CF_INVALID;
    xw=has_four(p->x);ow=has_four(p->o);
    if(xw&&ow)return CF_INVALID;
    if(xw)return CF_X_WINS;
    if(ow)return CF_O_WINS;
    return (count_bits(p->x|p->o)==42)?CF_DRAW:CF_ONGOING;
}
uint8_t cf_legal_columns(const ConnectFourPosition*p){
    uint8_t out=0;
    if(cf_status(p)!=CF_ONGOING)return 0;
    for(unsigned c=0;c<7;c++)if(!((p->x|p->o)&(UINT64_C(1)<<(c*7+5))))out|=(uint8_t)(1u<<c);
    return out;
}
int cf_play(ConnectFourPosition*p,unsigned column){
    uint64_t occ,bit;
    if(column>=7||cf_status(p)!=CF_ONGOING)return 0;
    occ=p->x|p->o;
    for(unsigned r=0;r<6;r++){
        bit=UINT64_C(1)<<(column*7+r);
        if(!(occ&bit)){
            if(p->turn==0)p->x|=bit;else p->o|=bit;
            p->turn^=1u;return 1;
        }
    }
    return 0;
}
int cf_first_column(const ConnectFourPosition*p){
    uint8_t m;int status=cf_status(p);
    if(status==CF_INVALID)return -2;
    if(status!=CF_ONGOING)return -1;
    m=cf_legal_columns(p);
    for(int c=0;c<7;c++)if(m&(1u<<c))return c;
    return -1;
}
