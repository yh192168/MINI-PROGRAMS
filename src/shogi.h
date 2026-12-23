#ifndef MINI_SHOGI_H
#define MINI_SHOGI_H

#include <stdint.h>

#define SHOGI_SQUARES 81
#define SHOGI_HAND_TYPES 7

/* Piece codes: 0 is empty; low 4 bits are the piece kind.
   Bit 4 identifies White. Kinds 1..14 include promoted pieces. */
enum Piece {
    EMPTY = 0,
    PAWN = 1, LANCE, KNIGHT, SILVER, GOLD, BISHOP, ROOK, KING,
    PRO_PAWN, PRO_LANCE, PRO_KNIGHT, PRO_SILVER, HORSE, DRAGON
};

#define WHITE_BIT 16
#define PIECE_KIND(p) ((p) & 15)
#define PIECE_SIDE(p) (((p) & WHITE_BIT) != 0)
#define MAKE_PIECE(side, kind) ((uint8_t)((kind) | ((side) ? WHITE_BIT : 0)))

typedef struct {
    uint8_t board[SHOGI_SQUARES];
    uint8_t hand[2][SHOGI_HAND_TYPES];
    uint8_t side_to_move; /* 0 = Black, 1 = White */
} Position;

void position_start(Position *p);

#endif
