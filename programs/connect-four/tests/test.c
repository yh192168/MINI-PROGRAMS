#include "../reference/connect_four.h"
#include <assert.h>
#include <stdio.h>
static void play(ConnectFourPosition*p,unsigned c){assert(cf_play(p,c));}
static void set(ConnectFourPosition*p,unsigned c,unsigned r,int x){uint64_t b=UINT64_C(1)<<(c*7+r);if(x)p->x|=b;else p->o|=b;}
int main(void){
    ConnectFourPosition p;
    cf_start(0);assert(cf_status(0)==CF_INVALID&&cf_first_column(0)==-2);
    cf_start(&p);assert(cf_status(&p)==CF_ONGOING&&cf_legal_columns(&p)==0x7f&&cf_first_column(&p)==0);
    assert(!cf_play(&p,7));
    play(&p,0);play(&p,0);play(&p,1);play(&p,1);play(&p,2);play(&p,2);play(&p,3);
    assert(cf_status(&p)==CF_X_WINS&&cf_first_column(&p)==-1&&!cf_legal_columns(&p));
    assert(!cf_play(&p,4));
    cf_start(&p);play(&p,0);play(&p,1);play(&p,0);play(&p,1);play(&p,0);play(&p,1);play(&p,0);
    assert(cf_status(&p)==CF_X_WINS);
    /* O can also win in a horizontal line after X makes harmless edge moves. */
    cf_start(&p);play(&p,6);play(&p,0);play(&p,6);play(&p,1);
    play(&p,5);play(&p,2);play(&p,5);play(&p,3);
    assert(cf_status(&p)==CF_O_WINS&&cf_first_column(&p)==-1);
    cf_start(&p);
    set(&p,0,0,1);set(&p,1,0,0);set(&p,1,1,1);
    set(&p,2,0,0);set(&p,2,1,0);set(&p,2,2,1);
    set(&p,3,0,0);set(&p,3,1,0);set(&p,3,2,0);set(&p,3,3,1);
    p.turn=0;assert(cf_status(&p)==CF_X_WINS);
    cf_start(&p);
    {
        const unsigned char cells[7][6]={
            {0,0,0,1,0,0},{1,1,0,1,1,0},{1,0,1,0,0,1},
            {0,0,1,1,1,0},{1,1,1,0,0,0},{1,1,0,1,1,1},{0,1,1,0,0,0}
        };
        for(unsigned c=0;c<7;c++)for(unsigned r=0;r<6;r++)set(&p,c,r,cells[c][r]);
    }
    assert(cf_status(&p)==CF_DRAW&&cf_first_column(&p)==-1);
    cf_start(&p);p.x=1;p.o=1;assert(cf_status(&p)==CF_INVALID);
    cf_start(&p);p.x=(UINT64_C(1)<<0)|(UINT64_C(1)<<2);assert(cf_status(&p)==CF_INVALID);
    cf_start(&p);p.x=UINT64_C(1)<<6;assert(cf_status(&p)==CF_INVALID);
    cf_start(&p);p.turn=2;assert(cf_status(&p)==CF_INVALID);
    puts("Connect Four reference tests: PASS");return 0;
}
