#ifndef MINI_SHOGI_H
#define MINI_SHOGI_H

#include <stddef.h>
#include <stdint.h>

#define SHOGI_SQUARES 81
#define SHOGI_HAND_TYPES 7
#ifndef SHOGI_MAX_MOVES
#define SHOGI_MAX_MOVES 2048
#endif

/* Piece codes: 0 is empty; low 4 bits are the piece kind.
   Bit 4 identifies White. Kinds 1..14 include promoted pieces. */
enum Piece {
    EMPTY = 0,
    PAWN = 1, LANCE, KNIGHT, SILVER, GOLD, BISHOP, ROOK, KING,
    PRO_PAWN, PRO_LANCE, PRO_KNIGHT, PRO_SILVER, HORSE, DRAGON
};

#ifdef MINI_SHOGI_PIECE_SIDE_LSB
/* Experimental encoding: kind occupies bits 1..4 and side occupies bit 0.
   It is a bijection over all 28 non-empty Shogi piece/color combinations. */
#define PIECE_KIND(p) ((p) >> 1)
#define PIECE_SIDE(p) ((p) & 1)
#define MAKE_PIECE(side, kind) ((uint8_t)(((kind) << 1) | ((side) & 1)))
#else
#define WHITE_BIT 16
#define PIECE_KIND(p) ((p) & 15)
#define PIECE_SIDE(p) (((p) & WHITE_BIT) != 0)
#define MAKE_PIECE(side, kind) ((uint8_t)((kind) | ((side) ? WHITE_BIT : 0)))
#endif

typedef struct {
#ifdef MINI_SHOGI_PACKED_BOARD
    /* 81 five-bit piece codes need 51 bytes; one pad byte permits
       a uniform 16-bit extraction window at square 80. */
    uint8_t board[52];
#else
    uint8_t board[SHOGI_SQUARES];
#endif
    uint8_t hand[2][SHOGI_HAND_TYPES];
    uint8_t side_to_move; /* 0 = Black, 1 = White */
#ifdef MINI_SHOGI_CACHED_KINGS
    uint8_t king_square[2];
#endif
#ifndef MINI_SHOGI_NO_MOVE_NUMBER
    uint32_t move_number; /* SFEN move number; the initial position is 1 */
#endif
} Position;

#ifdef MINI_SHOGI_PACKED_BOARD
static inline uint8_t shogi_board_get(const Position *p, unsigned int square)
{
    unsigned int bit = square * 5u;
    unsigned int index = bit >> 3;
    unsigned int shift = bit & 7u;
    unsigned int word = (unsigned int)p->board[index] |
                        ((unsigned int)p->board[index + 1u] << 8);
    return (uint8_t)((word >> shift) & 31u);
}

static inline void shogi_board_set(Position *p, unsigned int square,
                                   uint8_t piece)
{
    unsigned int bit = square * 5u;
    unsigned int index = bit >> 3;
    unsigned int shift = bit & 7u;
    unsigned int word = (unsigned int)p->board[index] |
                        ((unsigned int)p->board[index + 1u] << 8);
    unsigned int mask = 31u << shift;
    word = (word & ~mask) | (((unsigned int)piece & 31u) << shift);
    p->board[index] = (uint8_t)word;
    p->board[index + 1u] = (uint8_t)(word >> 8);
}
#define BOARD_GET(p, square) shogi_board_get((p), (square))
#define BOARD_SET(p, square, piece) shogi_board_set((p), (square), (uint8_t)(piece))
#else
#define BOARD_GET(p, square) ((p)->board[(square)])
#define BOARD_SET(p, square, piece) ((p)->board[(square)] = (uint8_t)(piece))
#endif


/* Dynamic game history for repetition detection. Each entry stores the
   position and whether the move leading to it gave check. */
typedef struct {
    Position position;
    uint8_t gave_check;
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    size_t count;
    size_t capacity;
} GameHistory;

enum HistoryResult {
    HISTORY_NONE = 0,
    HISTORY_DRAW = 1,
    HISTORY_BLACK_LOSES = 2,
    HISTORY_WHITE_LOSES = 3,
    /* Explicit unresolved edge case; do not silently adjudicate it. */
    HISTORY_BOTH_PERPETUAL_CHECK = 4
};

enum DeclarationResult {
    DECLARATION_INVALID = -1,
    DECLARATION_LOSES = 0,
    DECLARATION_REPLAY = 1,
    DECLARATION_WINS = 2
};

void game_history_init(GameHistory *history);
void game_history_destroy(GameHistory *history);
int game_history_push(GameHistory *history, const Position *position,
                     int gave_check);
/* Returns HISTORY_* or -1 for invalid history. */
int game_history_result(const GameHistory *history);

/* A board move; promote selects optional or mandatory promotion. Drops use Drop. */
#ifdef MINI_SHOGI_PACKED_MOVE
typedef struct {
    uint16_t from : 7;
    uint16_t to : 7;
    uint16_t promote : 2;
} Move;
_Static_assert(sizeof(Move) == 2, "packed Move must occupy exactly 2 bytes");
#else
typedef struct {
    uint8_t from;
    uint8_t to;
    uint8_t promote; /* 0 = do not promote, 1 = promote */
} Move;
#endif

typedef struct {
    uint8_t to;
    uint8_t kind; /* unpromoted hand piece: PAWN through ROOK */
} Drop;

void position_start(Position *p);

/* Apply a generated pseudo-legal board move.
   Returns 1 on success and 0 without changing the position on failure.
   This does not handle promotion, drops, or self-check legality. */
int position_apply_pseudo_legal_move(Position *p, Move move);

/* Return 1 if square is attacked by by_side, 0 if not, or -1 on invalid input. */
int position_is_square_attacked(const Position *p, int square, int by_side);

/* Return 1 if side's sole king is in check, 0 if safe, or -1 if invalid. */
int position_in_check(const Position *p, int side);

/* Apply a board move with promotion validation and mover king-safety checks.
   Drops use position_apply_drop_if_king_safe. Returns 1 on success. */
int position_apply_legal_move(Position *p, Move move);

/* Generate hand-drop candidates obeying hand, nifu, and dead-rank rules.
   Self-check and pawn-drop mate are not filtered here. */
int generate_pseudo_legal_drops(const Position *p, Drop *out, int capacity);

/* Apply a drop under hand, square, nifu, dead-rank, king-safety, and
   uchifuzume rules. Returns 1 on success, 0 without mutation on failure. */
int position_drop_is_pseudo_legal(const Position *p, int side,
                                  int kind, int square);
int position_apply_drop_if_king_safe(Position *p, Drop drop);

/* Return 1 if side to move has at least one legal move, 0 if none, -1 invalid. */
int position_has_legal_move(const Position *p);

/* Return 1 for checkmate, 0 otherwise, or -1 for an invalid position. */
int position_is_checkmate(const Position *p);

#ifndef MINI_SHOGI_NO_MOVE_NUMBER
/* Outcome if side_to_move attempts an entering-king declaration. */
int position_entering_king_declaration(const Position *p);
/* Return 1 when the 500-move impasse is due and check has ended,
   0 when not yet due or check is still active, or -1 on invalid input. */
/* Mechanical 500-move impasse boundary detector.
   Returns 1 after move 500 when at least one king is in the opponent's camp
   and the side to move is no longer in check; 0 if the boundary is not met;
   -1 for an invalid position. The caller must separately establish the
   JSA Article 9 condition that neither side has a mating prospect. */
int position_impasse_due(const Position *p);
#endif

#ifndef MINI_SHOGI_STARTPOS_ONLY
/* Parse a four-field SFEN string, validate one king per side, and replace p. */
int position_from_sfen(Position *p, const char *sfen);
#endif

/* Parse and apply one USI board move or drop. */
int position_apply_usi_move(Position *p, const char *token);

/* Format one USI board move (out must hold 6 bytes) or drop (5 bytes). */
int format_usi_move(Move move, char out[6]);
int format_usi_drop(Drop drop, char out[5]);

/* Generate pseudo-legal board moves for side_to_move.
   Returns -1 for a null position or invalid side-to-move. If out is NULL or
   capacity is non-positive, counts moves without writing them. Otherwise
   writes at most capacity entries and returns the total count.
   Generated moves have promote = 0; promotion choice is supplied separately
   to position_apply_legal_move. Friendly pieces block destinations; enemy
   pieces may be captured. Self-check is not tested here. */
int generate_pseudo_legal(const Position *p, Move *out, int capacity);

#endif
