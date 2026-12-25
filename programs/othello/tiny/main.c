#include "core.h"
#include <stdio.h>
#include <string.h>
int main(void) {
    char board[65], side;
    OthelloBits x = 0, o = 0, own, other, moves;
    if (scanf("%64s %c", board, &side) != 2 ||
        strlen(board) != 64 || (side != 'X' && side != 'O'))
        return 2;
    for (unsigned i = 0; i < 64; ++i) {
        OthelloBits b = UINT64_C(1) << i;
        if (board[i] == 'X') x |= b;
        else if (board[i] == 'O') o |= b;
        else if (board[i] != '.') return 2;
    }
    own = side == 'X' ? x : o;
    other = side == 'X' ? o : x;
    moves = othello_legal_bits(own, other);
    if (!moves) {
        puts(othello_legal_bits(other, own) ? "PASS" : "END");
        return 0;
    }
    unsigned s = (unsigned)__builtin_ctzll(moves);
    printf("%c%u\n", 'a' + s % 8, 8 - s / 8);
    return 0;
}
