#include "../reference/othello.h"
#include <assert.h>
#include <stdio.h>
static uint64_t b(unsigned s){return UINT64_C(1)<<s;}
int main(void){
    OthelloPosition p,sim;
    othello_start(0);
    assert(!othello_legal_moves(0,0)&&!othello_legal_moves(0,2));
    assert(!othello_play(0,0)&&!othello_pass(0));
    assert(othello_game_over(0)&&othello_first_move(0)==-1);
    assert(othello_count(0,0)==0);
    othello_start(&p);
    assert(!othello_play(&p,64)&&!othello_play(&p,UINT32_MAX));
    assert(!othello_legal_moves(&p,2)&&othello_count(&p,2)==0);
    p.turn=2;assert(!othello_play(&p,0)&&!othello_pass(&p)&&othello_first_move(&p)==-1);p.turn=0;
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
    othello_start(&sim);
    for(unsigned ply=0;ply<128&&!othello_game_over(&sim);ply++){
        int m=othello_first_move(&sim);
        if(m<0){assert(othello_pass(&sim));continue;}
        assert(othello_play(&sim,(unsigned)m));
        assert(!(sim.black&sim.white));
        assert(othello_count(&sim,0)+othello_count(&sim,1)<=64);
    }
    assert(othello_game_over(&sim));
    puts("Othello reference tests: PASS");return 0;
}
