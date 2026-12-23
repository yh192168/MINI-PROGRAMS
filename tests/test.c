#include <assert.h>
#include <stdio.h>
#include "shogi.h"

int main(void)
{
    Position p;
    position_start(&p);

    assert(p.side_to_move == 0);
    assert(PIECE_KIND(p.board[4]) == KING);
    assert(PIECE_SIDE(p.board[4]) == 1);
    assert(PIECE_KIND(p.board[8 * 9 + 4]) == KING);
    assert(PIECE_SIDE(p.board[8 * 9 + 4]) == 0);

    /* Pawns belong on ranks c and g (zero-based ranks 2 and 6). */
    for (int file = 0; file < 9; ++file) {
        assert(PIECE_KIND(p.board[2 * 9 + file]) == PAWN);
        assert(PIECE_SIDE(p.board[2 * 9 + file]) == 1);
        assert(PIECE_KIND(p.board[6 * 9 + file]) == PAWN);
        assert(PIECE_SIDE(p.board[6 * 9 + file]) == 0);
    }

    for (int side = 0; side < 2; ++side)
        for (int i = 0; i < SHOGI_HAND_TYPES; ++i)
            assert(p.hand[side][i] == 0);

    puts("All tests passed.");
    return 0;
}
