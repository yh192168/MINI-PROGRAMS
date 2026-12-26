#include "../reference/nim.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
    NimPosition p={{0}},before;NimMove m;
    assert(nim_choose(0,&m)==-1&&nim_choose(&p,0)==-1);
    p.count=0;assert(nim_choose(&p,&m)==-1);
    p.count=3;p.piles[0]=3;p.piles[1]=4;p.piles[2]=5;
    assert(nim_choose(&p,&m)==1&&m.pile==0&&m.take==2);
    assert(nim_apply(&p,m));
    assert((p.piles[0]^p.piles[1]^p.piles[2])==0);
    assert(!nim_apply(&p,(NimMove){0,0})&&!nim_apply(&p,(NimMove){0,255}));
    p.count=3;p.piles[0]=1;p.piles[1]=2;p.piles[2]=3;
    assert(nim_choose(&p,&m)==1&&m.take==1);
    assert(nim_apply(&p,m));
    assert((p.piles[0]^p.piles[1]^p.piles[2])!=0);
    memset(&p,0,sizeof p);p.count=4;
    assert(nim_choose(&p,&m)==0);
    assert(!nim_apply(&p,(NimMove){0,1}));
    p.count=33;assert(nim_choose(&p,&m)==-1);
    memset(&p,0,sizeof p);p.count=2;p.piles[0]=1;p.piles[1]=0;
    before=p;assert(!nim_apply(&p,(NimMove){0,2})&&memcmp(&p,&before,sizeof p)==0);
    puts("Nim reference tests: PASS");return 0;
}
