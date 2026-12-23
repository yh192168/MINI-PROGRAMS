#include "shogi.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    Position p;
    Drop drops[SHOGI_MAX_MOVES + 1];
    int count;

    memset(&p, 0, sizeof(p));
    p.side_to_move = 0;

    /* Put both kings on Black's dead-rank row, far apart. */
    p.board[0] = MAKE_PIECE(0, KING);
    p.board[8] = MAKE_PIECE(1, KING);

    /* Make all seven hand-piece types available. */
    for (int i = 0; i < SHOGI_HAND_TYPES; ++i)
        p.hand[0][i] = 1;

    memset(drops, 0xa5, sizeof(drops));
    count = generate_pseudo_legal_drops(&p, drops, SHOGI_MAX_MOVES);
    if (count != 523) {
        fprintf(stderr, "expected 523 drop candidates, got %d\n", count);
        return 1;
    }

    for (int i = 0; i < count; ++i) {
        if (drops[i].to >= SHOGI_SQUARES ||
            drops[i].kind < PAWN || drops[i].kind > ROOK) {
            fprintf(stderr, "invalid drop at index %d\n", i);
            return 1;
        }
    }

    if (drops[SHOGI_MAX_MOVES].to != 0xa5 ||
        drops[SHOGI_MAX_MOVES].kind != 0xa5) {
        fputs("drop generator wrote past the 523-entry buffer\n", stderr);
        return 1;
    }

    puts("Fixed drop capacity test passed: exactly 523 candidates, no overflow.");
    return 0;
}
