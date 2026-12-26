#include "../reference/chess.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
static void play(ChessPosition*p,const char*s){ChessMove m;assert(chess_find_uci(p,s,&m));assert(chess_make(p,m));}
static unsigned perft(const ChessPosition*p,int depth){
    if(depth==0)return 1;
    ChessMove m[256];size_t n=chess_legal_moves(p,m,256);unsigned total=0;
    for(size_t i=0;i<n;i++){ChessPosition q=*p;assert(chess_make(&q,m[i]));total+=perft(&q,depth-1);}
    return total;
}
static void test_api_guards(void){
    ChessPosition p,before;ChessMove m;
    chess_start(0);
    assert(!chess_parse_fen(0,"8/8/8/8/8/8/8/8 w - - 0 1"));
    assert(!chess_parse_fen(&p,0));
    assert(chess_legal_moves(0,&m,1)==0);
    assert(chess_legal_moves(&p,0,1)==0);
    assert(chess_in_check(0,1));
    assert(!chess_bestmove(0,&m)&&!chess_bestmove(&p,0));
    assert(!chess_find_uci(0,"e2e4",&m)&&!chess_find_uci(&p,0,&m));
    chess_format_uci((ChessMove){0,0,0,0},0);
    assert(chess_parse_fen(&p,"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));
    before=p;
    assert(!chess_parse_fen(&p,"8/8/8/8/8/8/8/8 w - - 0 1"));
    assert(memcmp(&p,&before,sizeof p)==0);
    p.side=0;assert(chess_legal_moves(&p,&m,1)==0);p=before;
    assert(chess_find_uci(&p,"g1f3",&m));
    p.halfmove=UINT_MAX;before=p;
    assert(!chess_make(&p,m)&&memcmp(&p,&before,sizeof p)==0);
    assert(chess_parse_fen(&p,"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b KQkq - 0 4294967295"));
    m=(ChessMove){100,68,0,0};
    before=p;assert(!chess_make(&p,m)&&memcmp(&p,&before,sizeof p)==0);
    chess_start(&p);p.board[0]=0;p.ep=0;
    m=(ChessMove){16,0,0,CHESS_EP};before=p;
    assert(!chess_make(&p,m)&&memcmp(&p,&before,sizeof p)==0);
}
int main(void){
    ChessPosition p;ChessMove m,a[256];char s[6];
    test_api_guards();
    chess_start(&p);assert(chess_legal_moves(&p,a,256)==20);assert(perft(&p,3)==8902);assert(perft(&p,4)==197281);
    assert(chess_find_uci(&p,"e2e4",&m)&&chess_make(&p,m));
    assert(p.ep==36&&p.side==-1&&chess_legal_moves(&p,a,256)==20);
    play(&p,"a7a6");play(&p,"e4e5");play(&p,"d7d5");
    assert(chess_find_uci(&p,"e5d6",&m)&&(m.flags&CHESS_EP));
    assert(chess_make(&p,m)&&p.board[67]==0);
    assert(chess_parse_fen(&p,"r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1"));
    assert(chess_find_uci(&p,"e1g1",&m)&&(m.flags&CHESS_CASTLE));
    assert(chess_find_uci(&p,"e1c1",&m)&&(m.flags&CHESS_CASTLE));
    assert(chess_parse_fen(&p,"r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1"));
    assert(perft(&p,1)==48&&perft(&p,2)==2039&&perft(&p,3)==97862);
    assert(chess_parse_fen(&p,"7k/P7/8/8/8/8/8/7K w - - 0 1"));
    int promos=0;size_t n=chess_legal_moves(&p,a,256);
    for(size_t i=0;i<n;i++){chess_format_uci(a[i],s);if(!strncmp(s,"a7a8",4))promos++;}
    assert(promos==4);
    assert(chess_parse_fen(&p,"7k/6Q1/5K2/8/8/8/8/8 b - - 0 1"));
    assert(chess_status(&p)==CHESS_CHECKMATE);
    assert(chess_parse_fen(&p,"7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"));
    assert(chess_status(&p)==CHESS_STALEMATE);
    assert(chess_parse_fen(&p,"4k3/8/8/8/8/8/8/K3R3 w - - 0 1"));
    assert(!chess_find_uci(&p,"e1e8",&m));
    assert(chess_parse_fen(&p,"7k/8/8/8/8/8/8/7K w - - 100 1"));
    assert(chess_status(&p)==CHESS_FIFTY_MOVE);
    puts("Chess reference tests: PASS");return 0;
}
