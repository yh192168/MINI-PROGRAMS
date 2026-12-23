#include "shogi.h"

#include <assert.h>
#include <stdio.h>

int main(void)
{
    Position p;
    Move black_king = {76, 67, 0};
    Move white_king = {4, 13, 0};
    Move into_knight_attack = {67, 68, 0};

    position_start(&p);
    assert(p.king_square[0] == 76);
    assert(p.king_square[1] == 4);
    assert(position_in_check(&p, 0) == 0);
    assert(position_in_check(&p, 1) == 0);

    assert(position_apply_legal_move(&p, black_king) == 1);
    assert(p.king_square[0] == 67);
    assert(position_in_check(&p, 0) == 0);

    assert(position_apply_legal_move(&p, white_king) == 1);
    assert(p.king_square[1] == 13);
    assert(position_in_check(&p, 1) == 0);

    /* A White knight on 6f attacks 6h but not the Black king on 5h. */
    p.board[49] = MAKE_PIECE(1, KNIGHT);
    assert(position_in_check(&p, 0) == 0);

    /* 6h is pseudo-legal but attacked; the move must roll back board and cache. */
    assert(position_apply_legal_move(&p, into_knight_attack) == 0);
    assert(p.king_square[0] == 67);
    assert(p.board[67] == MAKE_PIECE(0, KING));
    assert(p.board[68] == EMPTY);
    assert(position_in_check(&p, 0) == 0);

    puts("Cached king tests passed: moves update cache and rejected moves restore it.");
    return 0;
}
