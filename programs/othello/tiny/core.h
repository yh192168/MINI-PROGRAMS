#ifndef OTHELLO_TINY_CORE_H
#define OTHELLO_TINY_CORE_H
#include <stdint.h>
typedef uint64_t OthelloBits;
#define OTHELLO_A UINT64_C(0x0101010101010101)
#define OTHELLO_H UINT64_C(0x8080808080808080)
static OthelloBits othello_shift(OthelloBits x, unsigned d) {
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
