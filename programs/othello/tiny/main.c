#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef uint64_t U;
#define A UINT64_C(0x0101010101010101)
#define H UINT64_C(0x8080808080808080)

static U shift(U x, unsigned d) {
    switch (d) {
    case 0: return x >> 8;
    case 1: return (x & ~H) >> 7;
    case 2: return (x & ~A) >> 9;
    case 3: return (x & ~H) << 1;
    case 4: return (x & ~A) >> 1;
    case 5: return (x & ~H) << 9;
    case 6: return x << 8;
    default: return (x & ~A) << 7;
    }
}

static U legal(U own, U other) {
    U empty = ~(own | other), moves = 0, line;
    for (unsigned d = 0; d < 8; ++d) {
        line = shift(own, d) & other;
        for (unsigned n = 0; n < 5; ++n)
            line |= shift(line, d) & other;
        moves |= shift(line, d) & empty;
    }
    return moves;
}

int main(void) {
    char board[65], side;
    U x = 0, o = 0, own, other, moves;
    if (scanf("%64s %c", board, &side) != 2 ||
        strlen(board) != 64 || (side != 'X' && side != 'O'))
        return 2;
    for (unsigned i = 0; i < 64; ++i) {
        U b = UINT64_C(1) << i;
        if (board[i] == 'X') x |= b;
        else if (board[i] == 'O') o |= b;
        else if (board[i] != '.') return 2;
    }
    own = side == 'X' ? x : o;
    other = side == 'X' ? o : x;
    moves = legal(own, other);
    if (!moves) {
        puts(legal(other, own) ? "PASS" : "END");
        return 0;
    }
    unsigned s = (unsigned)__builtin_ctzll(moves);
    printf("%c%u\n", 'a' + s % 8, 8 - s / 8);
    return 0;
}
