#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "shogi.h"

static Position declaration_position(void)
{
    static const int camp_squares[10] = {
        0, 1, 2, 3, 5, 6, 7, 8, 9, 10
    };
    Position p = {0};

    p.board[22] = MAKE_PIECE(0, KING);
    p.board[76] = MAKE_PIECE(1, KING);
    for (int i = 0; i < 10; ++i)
        p.board[camp_squares[i]] = MAKE_PIECE(0, GOLD);

    p.hand[0][ROOK - PAWN] = 1;
    p.hand[0][BISHOP - PAWN] = 1;
    p.hand[0][PAWN - PAWN] = 11;
    p.side_to_move = 0;
    p.move_number = 1;
    return p;
}

static Position white_declaration_position(void)
{
    static const int camp_squares[10] = {
        54, 55, 56, 57, 59, 60, 61, 62, 63, 64
    };
    Position p = {0};

    p.board[58] = MAKE_PIECE(1, KING);
    p.board[4] = MAKE_PIECE(0, KING);
    for (int i = 0; i < 10; ++i)
        p.board[camp_squares[i]] = MAKE_PIECE(1, GOLD);

    p.hand[1][ROOK - PAWN] = 1;
    p.hand[1][BISHOP - PAWN] = 1;
    p.hand[1][PAWN - PAWN] = 11;
    p.side_to_move = 1;
    p.move_number = 1;
    return p;
}

static int positions_equal(const Position *a, const Position *b)
{
    return memcmp(a->board, b->board, sizeof(a->board)) == 0 &&
           memcmp(a->hand, b->hand, sizeof(a->hand)) == 0 &&
           a->side_to_move == b->side_to_move &&
           a->move_number == b->move_number;
}

static void test_sfen_move_number(void)
{
    Position p;
    const char *base =
        "4k4/9/9/9/9/9/9/9/4K4 b - ";

    char sfen[96];
    snprintf(sfen, sizeof(sfen), "%s123", base);
    assert(position_from_sfen(&p, sfen) == 1);
    assert(p.move_number == 123);

    snprintf(sfen, sizeof(sfen), "%s0", base);
    assert(position_from_sfen(&p, sfen) == 0);
    snprintf(sfen, sizeof(sfen), "%s4294967296", base);
    assert(position_from_sfen(&p, sfen) == 0);
}

static void test_move_number_increments_for_board_move(void)
{
    Position p;

    position_start(&p);
    assert(p.move_number == 1);
    assert(position_apply_usi_move(&p, "7g7f") == 1);
    assert(p.move_number == 2);
    assert(p.side_to_move == 1);
}

static void test_move_number_increments_for_drop(void)
{
    Position p = {0};

    p.board[4] = MAKE_PIECE(1, KING);
    p.board[76] = MAKE_PIECE(0, KING);
    p.hand[0][PAWN - PAWN] = 1;
    p.side_to_move = 0;
    p.move_number = 23;

    assert(position_apply_usi_move(&p, "P*5e") == 1);
    assert(p.move_number == 24);
    assert(p.side_to_move == 1);
}

static void test_move_number_overflow_is_rejected_atomically(void)
{
    Position p;
    Position before;

    position_start(&p);
    p.move_number = UINT32_MAX;
    before = p;
    assert(position_apply_usi_move(&p, "7g7f") == 0);
    assert(positions_equal(&p, &before));

    memset(&p, 0, sizeof(p));
    p.board[4] = MAKE_PIECE(1, KING);
    p.board[76] = MAKE_PIECE(0, KING);
    p.hand[0][PAWN - PAWN] = 1;
    p.move_number = UINT32_MAX;
    before = p;
    assert(position_apply_usi_move(&p, "P*5e") == 0);
    assert(positions_equal(&p, &before));
}

static void test_entering_king_declaration_points(void)
{
    Position p = declaration_position();

    assert(position_entering_king_declaration(&p) == DECLARATION_WINS);

    p.hand[0][PAWN - PAWN] = 10;
    assert(position_entering_king_declaration(&p) == DECLARATION_REPLAY);

    p.hand[0][PAWN - PAWN] = 3;
    assert(position_entering_king_declaration(&p) == DECLARATION_LOSES);
}

static void test_entering_king_declaration_conditions(void)
{
    Position p = declaration_position();

    p.board[10] = EMPTY;
    p.hand[0][PAWN - PAWN] = 12;
    assert(position_entering_king_declaration(&p) == DECLARATION_LOSES);

    p = declaration_position();
    p.board[22] = EMPTY;
    p.board[31] = MAKE_PIECE(0, KING);
    assert(position_entering_king_declaration(&p) == DECLARATION_LOSES);

    p = declaration_position();
    p.board[4] = MAKE_PIECE(1, ROOK);
    assert(position_entering_king_declaration(&p) == DECLARATION_LOSES);

    p = declaration_position();
    p.move_number = 500;
    assert(position_entering_king_declaration(&p) == DECLARATION_WINS);
    p.move_number = 501;
    assert(position_entering_king_declaration(&p) == DECLARATION_LOSES);
}


static void test_white_entering_king_orientation(void)
{
    static const int camp_squares[10] = {
        72, 73, 74, 75, 77, 78, 79, 80, 63, 64
    };
    Position p = {0};

    p.board[58] = MAKE_PIECE(1, KING);
    p.board[4] = MAKE_PIECE(0, KING);
    for (int i = 0; i < 10; ++i)
        p.board[camp_squares[i]] = MAKE_PIECE(1, GOLD);
    p.hand[1][ROOK - PAWN] = 1;
    p.hand[1][BISHOP - PAWN] = 1;
    p.hand[1][PAWN - PAWN] = 11;
    p.side_to_move = 1;
    p.move_number = 1;

    assert(position_entering_king_declaration(&p) == DECLARATION_WINS);
}

static void test_promoted_major_piece_is_five_points(void)
{
    Position p = declaration_position();

    p.board[0] = MAKE_PIECE(0, HORSE);
    p.hand[0][BISHOP - PAWN] = 0;
    p.hand[0][PAWN - PAWN] = 12;
    assert(position_entering_king_declaration(&p) == DECLARATION_WINS);
}

/* Both kings on Black's dead-rank row maximize empty squares available
   for pawn/lance/knight drops: 72 + 72 + 63 + 4 * 79 = 523. */
static void test_rejected_drop_is_atomic(void)
{
    Position p = {0};
    Position before;
    Drop drop;

    p.board[0] = MAKE_PIECE(1, KING);
    p.board[4] = MAKE_PIECE(1, ROOK);
    p.board[76] = MAKE_PIECE(0, KING);
    p.hand[0][PAWN - PAWN] = 1;
    p.side_to_move = 0;
    p.move_number = 17;
    before = p;

    drop.to = 10;
    drop.kind = PAWN;
    assert(position_apply_drop_if_king_safe(&p, drop) == 0);
    assert(positions_equal(&p, &before));
}

static void test_maximal_hand_drop_candidate_count_fits_523(void)
{
    Position p = {0};
    Drop drops[SHOGI_MAX_MOVES];
    int count;

    p.board[0] = MAKE_PIECE(1, KING);
    p.board[8] = MAKE_PIECE(0, KING);
    p.side_to_move = 0;
    for (int kind = PAWN; kind <= ROOK; ++kind)
        p.hand[0][kind - PAWN] = 1;

    count = generate_pseudo_legal_drops(&p, drops, SHOGI_MAX_MOVES);
    assert(count == 523);
    assert(count <= SHOGI_MAX_MOVES);
}

static void test_500_move_impasse_waits_for_check_to_end(void)
{
    Position p = declaration_position();

    p.move_number = 500;
    assert(position_impasse_due(&p) == 0);

    p.move_number = 501;
    assert(position_impasse_due(&p) == 1);

    p.board[4] = MAKE_PIECE(1, ROOK);
    assert(position_impasse_due(&p) == 0);

    p.board[4] = EMPTY;
    assert(position_impasse_due(&p) == 1);
}


static void test_entering_king_declaration_for_white(void)
{
    Position p = white_declaration_position();

    assert(position_entering_king_declaration(&p) == DECLARATION_WINS);

    p.hand[1][PAWN - PAWN] = 10;
    assert(position_entering_king_declaration(&p) == DECLARATION_REPLAY);

    p.hand[1][PAWN - PAWN] = 3;
    assert(position_entering_king_declaration(&p) == DECLARATION_LOSES);

    p = white_declaration_position();
    p.board[58] = EMPTY;
    p.board[49] = MAKE_PIECE(1, KING);
    assert(position_entering_king_declaration(&p) == DECLARATION_LOSES);

    p = white_declaration_position();
    p.move_number = 501;
    assert(position_entering_king_declaration(&p) == DECLARATION_LOSES);
}


static void test_impasse_requires_an_entered_king(void)
{
    Position p;

    p = declaration_position();
    p.move_number = 0;
    assert(position_impasse_due(&p) == -1);

    p = declaration_position();
    p.move_number = 501;
    p.board[75] = MAKE_PIECE(0, ROOK); /* Non-moving White king is checked. */
    assert(position_in_check(&p, 1) == 1);
    assert(position_impasse_due(&p) == -1);

    position_start(&p);
    p.move_number = 501;
    assert(position_impasse_due(&p) == 0);

    p = declaration_position();
    p.move_number = 501;
    assert(position_impasse_due(&p) == 1);

    p = white_declaration_position();
    p.move_number = 501;
    assert(position_impasse_due(&p) == 1);

    p = declaration_position();
    p.move_number = 501;
    p.board[76] = EMPTY; /* missing White king */
    assert(position_impasse_due(&p) == -1);
}

int main(void)
{
    test_sfen_move_number();
    test_move_number_increments_for_board_move();
    test_move_number_increments_for_drop();
    test_move_number_overflow_is_rejected_atomically();
    test_entering_king_declaration_points();
    test_entering_king_declaration_for_white();
    test_impasse_requires_an_entered_king();
    test_entering_king_declaration_conditions();
    test_white_entering_king_orientation();
    test_promoted_major_piece_is_five_points();
    test_rejected_drop_is_atomic();
    test_maximal_hand_drop_candidate_count_fits_523();
    test_500_move_impasse_waits_for_check_to_end();
    puts("Rule tests passed.");
    return 0;
}
