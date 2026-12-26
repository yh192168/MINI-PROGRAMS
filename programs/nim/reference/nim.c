#include "nim.h"
int nim_choose(const NimPosition*p,NimMove*m){
    unsigned x=0;
    if(!p||!m||p->count==0||p->count>NIM_MAX_PILES)return -1;
    for(unsigned i=0;i<p->count;i++)x^=p->piles[i];
    if(x){
        for(unsigned i=0;i<p->count;i++){
            unsigned target=p->piles[i]^x;
            if(target<p->piles[i]){m->pile=(uint8_t)i;m->take=(uint8_t)(p->piles[i]-target);return 1;}
        }
        return -1;
    }
    for(unsigned i=0;i<p->count;i++)if(p->piles[i]){m->pile=(uint8_t)i;m->take=1;return 1;}
    return 0;
}
int nim_apply(NimPosition*p,NimMove m){
    NimMove chosen;
    if(!p||nim_choose(p,&chosen)<0||m.pile>=p->count||m.take==0||m.take>p->piles[m.pile])return 0;
    p->piles[m.pile]=(uint8_t)(p->piles[m.pile]-m.take);return 1;
}
