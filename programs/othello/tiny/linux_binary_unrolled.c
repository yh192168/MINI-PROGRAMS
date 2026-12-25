#include <stdint.h>

/* Othello bitboard selector, unrolled eight-ray experiment. */
typedef uint64_t U;
#define A UINT64_C(0x0101010101010101)
#define H UINT64_C(0x8080808080808080)
#define N(x) ((x)>>8)
#define NE(x) (((x)&~H)>>7)
#define NW(x) (((x)&~A)>>9)
#define E(x) (((x)&~H)<<1)
#define W(x) (((x)&~A)>>1)
#define SE(x) (((x)&~H)<<7)
#define S(x) ((x)<<8)
#define SW(x) (((x)&~A)<<7)

#define RAY(F) do { \
    U t=F(own)&other; \
    t|=F(t)&other; t|=F(t)&other; t|=F(t)&other; \
    t|=F(t)&other; t|=F(t)&other; \
    moves|=F(t)&empty; \
} while(0)

static long sc(long n,long a,long b,long c) {
    long r;
    __asm__ volatile("syscall":"=a"(r):"0"(n),"D"(a),"S"(b),"d"(c):"rcx","r11","memory","cc");
    return r;
}

__attribute__((noreturn,used)) void _start(void) {
    U input[2],own,other,empty,moves=0;
    unsigned char v;
    if(sc(0,0,(long)input,16)!=16) {
        sc(60,2,0,0);
        __builtin_unreachable();
    }
    own=input[0]; other=input[1]; empty=~(own|other);
    RAY(N); RAY(NE); RAY(NW); RAY(E);
    RAY(W); RAY(SE); RAY(S); RAY(SW);
    if(!moves) {
        U swap=own; own=other; other=swap;
        empty=~(own|other);
        RAY(N); RAY(NE); RAY(NW); RAY(E);
        RAY(W); RAY(SE); RAY(S); RAY(SW);
        v=moves?64:65;
    } else v=(unsigned char)__builtin_ctzll(moves);
    sc(1,1,(long)&v,1);
    sc(60,0,0,0);
    __builtin_unreachable();
}
