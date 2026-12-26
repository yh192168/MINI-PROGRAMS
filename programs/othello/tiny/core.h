#ifndef OTHELLO_TINY_CORE_H
#define OTHELLO_TINY_CORE_H
#include <stdint.h>
typedef uint64_t OthelloBits;
#ifdef OTHELLO_FORCE_INLINE_SHIFT
#define OTHELLO_SHIFT_LINKAGE static inline __attribute__((always_inline))
#else
#define OTHELLO_SHIFT_LINKAGE static
#endif
#define OTHELLO_A UINT64_C(0x0101010101010101)
#define OTHELLO_H UINT64_C(0x8080808080808080)
OTHELLO_SHIFT_LINKAGE OthelloBits othello_shift(OthelloBits x, unsigned d) {
#ifdef OTHELLO_BRANCH_SHIFT
    return d==0 ? x>>8 :
           d==1 ? (x&~OTHELLO_H)>>7 :
           d==2 ? (x&~OTHELLO_A)>>9 :
           d==3 ? (x&~OTHELLO_H)<<1 :
           d==4 ? (x&~OTHELLO_A)>>1 :
           d==5 ? (x&~OTHELLO_H)<<9 :
           d==6 ? x<<8 : (x&~OTHELLO_A)<<7;
#elif defined(OTHELLO_TABLE_SHIFT)
    static const uint8_t dirs[8]={8,39,73,49,65,57,24,87};
    uint8_t v=dirs[d];
    if(v&32) x&=~OTHELLO_H;
    else if(v&64) x&=~OTHELLO_A;
    return v&16 ? x<<(v&15) : x>>(v&15);
#elif defined(OTHELLO_COMPACT_MASK_SHIFT)
    static const uint8_t dirs[8]={8,39,73,49,65,57,24,87};
    uint8_t v=dirs[d];
    OthelloBits mask=~OTHELLO_H;
    if(v&64) mask<<=1;
    if(v&96) x&=mask;
    return v&16 ? x<<(v&15) : x>>(v&15);
#else
    switch (d) {
    case 0: return x >> 8;
    case 1: return (x & ~OTHELLO_H) >> 7;
    case 2: return (x & ~OTHELLO_A) >> 9;
    case 3: return (x & ~OTHELLO_H) << 1;
    case 4: return (x & ~OTHELLO_A) >> 1;
    case 5: return (x & ~OTHELLO_H) << 9;
    case 6: return x << 8;
    default: return (x & ~OTHELLO_A) << 7;
    }
#endif
}
static OthelloBits othello_legal_bits(OthelloBits own, OthelloBits other) {
    OthelloBits empty = ~(own | other), moves = 0, line;
    for (unsigned d = 0; d < 8; ++d) {
        line = othello_shift(own, d) & other;
        for (unsigned n = 0; n < 5; ++n)
            line |= othello_shift(line, d) & other;
        moves |= othello_shift(line, d) & empty;
    }
    return moves;
}
#endif
