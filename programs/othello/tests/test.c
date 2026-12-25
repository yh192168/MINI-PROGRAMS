#include "../reference/othello.h"
#include <assert.h>
#include <stdio.h>
static uint64_t b(unsigned s){return UINT64_C(1)<<s;}
int main(void){
    OthelloPosition p;othello_start(&p);
    assert(othello_count(&p,0)==2&&othello_count(&p,1)==2);
    assert(othello_legal_moves(&p,0)==(b(20)|b(29)|b(34)|b(43)));
    assert(othello_first_move(&p)==20);
    assert(othello_play(&p,43));
    assert(p.turn==1&&(p.black&b(35))&&!(p.white&b(35)));
    assert(othello_count(&p,0)==4&&othello_count(&p,1)==1);
    assert(!othello_play(&p,43));
    p.black=b(1);p.white=b(0);p.turn=0;
    assert(!othello_legal_moves(&p,0)&&othello_legal_moves(&p,1)==b(2));
    assert(othello_pass(&p)&&p.turn==1&&othello_first_move(&p)==2);
    p.black=0;p.white=0;p.turn=0;
    for(int dr=-1;dr<=1;dr++)for(int dc=-1;dc<=1;dc++)if(dr||dc){
        unsigned mid=(unsigned)((3+dr)*8+(3+dc));
        unsigned end=(unsigned)((3+2*dr)*8+(3+2*dc));
        p.white|=b(mid);p.black|=b(end);
    }
    assert(othello_legal_moves(&p,0)&b(27));
    assert(othello_play(&p,27));
    assert(othello_count(&p,0)==17&&othello_count(&p,1)==0);
    puts("Othello reference tests: PASS");return 0;
}
