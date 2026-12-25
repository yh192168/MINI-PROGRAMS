#include "core.h"

/* Binary protocol: 8-byte little-endian own bitboard, then other bitboard.
   Output: 0..63 = lowest legal square, 64 = pass, 65 = game over. */
static long sc(long n,long a,long b,long c){
    long r;
    __asm__ volatile("syscall":"=a"(r):"0"(n),"D"(a),"S"(b),"d"(c):"rcx","r11","memory","cc");
    return r;
}
__attribute__((noreturn,used)) void _start(void){
    unsigned char b[16],v;
    unsigned long own=0,other=0,m;
    if(sc(0,0,(long)b,16)!=16) sc(60,2,0,0);
    for(int i=7;i>=0;--i) own=own<<8|b[i];
    for(int i=15;i>=8;--i) other=other<<8|b[i];
    m=othello_legal_bits(own,other);
    if(!m){
        m=othello_legal_bits(other,own);
        v=m?64:65;
    }else v=__builtin_ctzll(m);
    sc(1,1,(long)&v,1);
    sc(60,0,0,0);
    __builtin_unreachable();
}
