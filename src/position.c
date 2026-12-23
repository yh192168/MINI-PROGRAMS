#include "shogi.h"

void position_start(Position *p)
{
    static const uint8_t back_rank[9] = {
        LANCE, KNIGHT, SILVER, GOLD, KING, GOLD, SILVER, KNIGHT, LANCE
    };
    static const uint8_t hand_rank[9] = {
        ROOK, BISHOP, 0, 0, 0, 0, 0, BISHOP, ROOK
    };

    for (int i = 0; i < SHOGI_SQUARES; ++i)
        p->board[i] = EMPTY;

    for (int side = 0; side < 2; ++side)
        for (int i = 0; i < SHOGI_HAND_TYPES; ++i)
            p->hand[side][i] = 0;

    /* Board index = rank * 9 + file. Black starts at the bottom. */
    for (int file = 0; file < 9; ++file) {
        p->board[file] = MAKE_PIECE(1, back_rank[8 - file]);
        p->board[9 + file] = hand_rank[file]
            ? MAKE_PIECE(1, hand_rank[file]) : EMPTY;
        p->board[2 * 9 + file] = MAKE_PIECE(1, PAWN);
        p->board[6 * 9 + file] = MAKE_PIECE(0, PAWN);
        p->board[7 * 9 + file] = hand_rank[file]
            ? MAKE_PIECE(0, hand_rank[file]) : EMPTY;
        p->board[8 * 9 + file] = MAKE_PIECE(0, back_rank[file]);
    }

    p->side_to_move = 0;
}
