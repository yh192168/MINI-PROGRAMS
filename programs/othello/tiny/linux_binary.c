#include "core.h"

/* Input: two little-endian uint64 bitboards. Output: move, PASS, or END. */
static long sc(long n,long a,long b,long c){
    long r;
    __asm__ volatile("syscall":"=a"(r):"0"(n),"D"(a),"S"(b),"d"(c):"rcx","r11","memory","cc");
    return r;
}
__attribute__((noreturn,used)) void _start(void){
#ifdef OTHELLO_NONVOLATILE_INPUT
    OthelloBits in[2];
#else
    volatile OthelloBits in[2];
#endif
    OthelloBits own,other,m;
    unsigned char v;
    if(sc(0,0,(long)in,16)!=16){
        sc(60,2,0,0);
        __builtin_unreachable();
    }
    own=in[0];other=in[1];
    m=othello_legal_bits(own,other);
    if(!m){
        m=othello_legal_bits(other,own);
        v=m?64:65;
    }else v=(unsigned char)__builtin_ctzll(m);
    sc(1,1,(long)&v,1);
    sc(60,0,0,0);
    __builtin_unreachable();
}
