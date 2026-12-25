#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "shogi.h"

#ifdef MINI_SHOGI_DIRECT_ATTACK
static int reference_is_square_attacked(const Position *position,
                                        int square, int by_side)
{
    Position probe = *position;
    Move moves[SHOGI_MAX_MOVES];
    int count;

    probe.board[square] = EMPTY;
    probe.side_to_move = (uint8_t)by_side;
    count = generate_pseudo_legal(&probe, moves, SHOGI_MAX_MOVES);
    assert(count >= 0 && count <= SHOGI_MAX_MOVES);
    for (int i = 0; i < count; ++i)
        if (moves[i].to == square)
            return 1;
    return 0;
}

static void verify_direct_attack_equivalence(const Position *position)
{
    for (int side = 0; side < 2; ++side)
        for (int square = 0; square < SHOGI_SQUARES; ++square)
            assert(position_is_square_attacked(position, square, side) ==
                   reference_is_square_attacked(position, square, side));
}
#endif

static void empty_position(Position *p, int side)
{
    memset(p, 0, sizeof(*p));
    p->side_to_move = (uint8_t)side;
}

/* Compare semantic position fields, not implementation-defined struct padding. */
static int positions_equal(const Position *a, const Position *b)
{
    return memcmp(a->board, b->board, sizeof(a->board)) == 0 &&
           memcmp(a->hand, b->hand, sizeof(a->hand)) == 0 &&
           a->side_to_move == b->side_to_move &&
           a->move_number == b->move_number;
}

static int has_move(const Move *moves, int count, int from, int to)
{
    for (int i = 0; i < count; ++i)
        if (moves[i].from == from && moves[i].to == to)
            return 1;
    return 0;
}

static int has_drop(const Drop *drops, int count, int kind, int to)
{
    for (int i = 0; i < count; ++i)
        if (drops[i].kind == kind && drops[i].to == to)
            return 1;
    return 0;
}

static void test_start_position(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];
    position_start(&p);
    assert(p.side_to_move == 0);
    assert(PIECE_KIND(p.board[4]) == KING);
    assert(PIECE_SIDE(p.board[4]) == 1);
    assert(PIECE_KIND(p.board[8 * 9 + 4]) == KING);
    assert(PIECE_SIDE(p.board[8 * 9 + 4]) == 0);

    /* Standard rook/bishop files, with columns displayed as 9 to 1. */
    assert(p.board[9 + 1] == MAKE_PIECE(1, ROOK));
    assert(p.board[9 + 7] == MAKE_PIECE(1, BISHOP));
    assert(p.board[7 * 9 + 1] == MAKE_PIECE(0, BISHOP));
    assert(p.board[7 * 9 + 7] == MAKE_PIECE(0, ROOK));
    assert(p.board[9 + 0] == EMPTY && p.board[9 + 8] == EMPTY);
    assert(p.board[7 * 9 + 0] == EMPTY && p.board[7 * 9 + 8] == EMPTY);

    {
        int piece_counts[2][15] = {{0}};
        for (int square = 0; square < SHOGI_SQUARES; ++square) {
            uint8_t piece = p.board[square];
            if (piece != EMPTY)
                ++piece_counts[PIECE_SIDE(piece)][PIECE_KIND(piece)];
        }
        assert(piece_counts[0][KING] == 1);
        assert(piece_counts[1][KING] == 1);
        assert(piece_counts[0][ROOK] == 1);
        assert(piece_counts[1][ROOK] == 1);
        assert(piece_counts[0][BISHOP] == 1);
        assert(piece_counts[1][BISHOP] == 1);
    }

    for (int file = 0; file < 9; ++file) {
        assert(PIECE_KIND(p.board[2 * 9 + file]) == PAWN);
        assert(PIECE_SIDE(p.board[2 * 9 + file]) == 1);
        assert(PIECE_KIND(p.board[6 * 9 + file]) == PAWN);
        assert(PIECE_SIDE(p.board[6 * 9 + file]) == 0);
    }
    for (int side = 0; side < 2; ++side)
        for (int i = 0; i < SHOGI_HAND_TYPES; ++i)
            assert(p.hand[side][i] == 0);

    assert(generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES) == 30);
}

static void test_pawn_and_orientation(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];
    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, PAWN);
    int n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 1 && has_move(moves, n, 40, 31));

    empty_position(&p, 1);
    p.board[4 * 9 + 4] = MAKE_PIECE(1, PAWN);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 1 && has_move(moves, n, 40, 49));
}

static void test_knight_and_silver(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];
    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, KNIGHT);
    int n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 2);
    assert(has_move(moves, n, 40, 21));
    assert(has_move(moves, n, 40, 23));

    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, SILVER);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 5);
    assert(has_move(moves, n, 40, 30));
    assert(has_move(moves, n, 40, 31));
    assert(has_move(moves, n, 40, 32));
    assert(has_move(moves, n, 40, 48));
    assert(has_move(moves, n, 40, 50));
}


static void test_silver_and_gold_both_sides(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];
    int n;

    /* Black silver: forward three squares and backward diagonals. */
    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, SILVER);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 5);
    assert(has_move(moves, n, 40, 30));
    assert(has_move(moves, n, 40, 31));
    assert(has_move(moves, n, 40, 32));
    assert(has_move(moves, n, 40, 48));
    assert(has_move(moves, n, 40, 50));

    /* White silver is the vertical mirror of Black silver. */
    empty_position(&p, 1);
    p.board[40] = MAKE_PIECE(1, SILVER);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 5);
    assert(has_move(moves, n, 40, 48));
    assert(has_move(moves, n, 40, 49));
    assert(has_move(moves, n, 40, 50));
    assert(has_move(moves, n, 40, 30));
    assert(has_move(moves, n, 40, 32));

    /* Black gold: three forward, two sideways, one backward. */
    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, GOLD);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 6);
    assert(has_move(moves, n, 40, 30));
    assert(has_move(moves, n, 40, 31));
    assert(has_move(moves, n, 40, 32));
    assert(has_move(moves, n, 40, 39));
    assert(has_move(moves, n, 40, 41));
    assert(has_move(moves, n, 40, 49));

    /* White gold is the vertical mirror of Black gold. */
    empty_position(&p, 1);
    p.board[40] = MAKE_PIECE(1, GOLD);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 6);
    assert(has_move(moves, n, 40, 48));
    assert(has_move(moves, n, 40, 49));
    assert(has_move(moves, n, 40, 50));
    assert(has_move(moves, n, 40, 39));
    assert(has_move(moves, n, 40, 41));
    assert(has_move(moves, n, 40, 31));
}


static void test_promoted_minors_both_sides(void)
{
    static const int black_gold_destinations[6] = {30, 31, 32, 39, 41, 49};
    static const int white_gold_destinations[6] = {48, 49, 50, 39, 41, 31};
    static const int promoted_kinds[4] = {
        PRO_PAWN, PRO_LANCE, PRO_KNIGHT, PRO_SILVER
    };
    Position p;
    Move moves[SHOGI_MAX_MOVES];

    for (int side = 0; side < 2; ++side) {
        const int *destinations =
            side == 0 ? black_gold_destinations : white_gold_destinations;

        for (int i = 0; i < 4; ++i) {
            empty_position(&p, side);
            p.board[40] = MAKE_PIECE(side, promoted_kinds[i]);
            int n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
            assert(n == 6);
            for (int j = 0; j < 6; ++j)
                assert(has_move(moves, n, 40, destinations[j]));
        }
    }
}


static void test_lance_and_knight_both_sides(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];
    int n;

    /* Lance moves forward only; White's direction is mirrored. */
    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, LANCE);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 4);
    assert(has_move(moves, n, 40, 31));
    assert(has_move(moves, n, 40, 22));
    assert(has_move(moves, n, 40, 13));
    assert(has_move(moves, n, 40, 4));

    empty_position(&p, 1);
    p.board[40] = MAKE_PIECE(1, LANCE);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 4);
    assert(has_move(moves, n, 40, 49));
    assert(has_move(moves, n, 40, 58));
    assert(has_move(moves, n, 40, 67));
    assert(has_move(moves, n, 40, 76));

    /* Knight jumps two ranks forward and one file sideways. */
    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, KNIGHT);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 2);
    assert(has_move(moves, n, 40, 21));
    assert(has_move(moves, n, 40, 23));

    empty_position(&p, 1);
    p.board[40] = MAKE_PIECE(1, KNIGHT);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 2);
    assert(has_move(moves, n, 40, 57));
    assert(has_move(moves, n, 40, 59));
}

static void test_dead_rank_movement_limits(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];
    int n;

    /* Black pawn and lance have no forward destination from rank 0. */
    empty_position(&p, 0);
    p.board[0] = MAKE_PIECE(0, PAWN);
    p.board[9] = MAKE_PIECE(0, LANCE);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 0);

    /* Black knight cannot jump beyond rank 0 from ranks 0 or 1. */
    empty_position(&p, 0);
    p.board[0] = MAKE_PIECE(0, KNIGHT);
    p.board[9] = MAKE_PIECE(0, KNIGHT);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 0);

    /* White pawn and lance have no forward destination from rank 8. */
    empty_position(&p, 1);
    p.board[80] = MAKE_PIECE(1, PAWN);
    p.board[71] = MAKE_PIECE(1, LANCE);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 0);

    /* White knight cannot jump beyond rank 8 from ranks 7 or 8. */
    empty_position(&p, 1);
    p.board[71] = MAKE_PIECE(1, KNIGHT);
    p.board[80] = MAKE_PIECE(1, KNIGHT);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 0);
}

static void test_sliding_and_blockers(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];
    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, ROOK);
    p.board[2 * 9 + 4] = MAKE_PIECE(0, PAWN);
    p.board[6 * 9 + 4] = MAKE_PIECE(1, PAWN);
    int n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 12);
    assert(!has_move(moves, n, 40, 22));
    assert(!has_move(moves, n, 40, 13));
    assert(has_move(moves, n, 40, 58));

    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, BISHOP);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 16);
}

static void test_promoted_gold_movement_and_king(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];
    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, PRO_PAWN);
    int n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 6);
    assert(has_move(moves, n, 40, 31));
    assert(has_move(moves, n, 40, 49));

    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, KING);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 8);
}

static void test_lance_gold_horse_dragon(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];

    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, LANCE);
    int n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 4);
    assert(has_move(moves, n, 40, 4));

    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, GOLD);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 6);

    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, HORSE);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 20);
    assert(has_move(moves, n, 40, 31)); /* orthogonal step */

    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, DRAGON);
    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 20);
    assert(has_move(moves, n, 40, 30)); /* diagonal step */
}


static void test_rook_blockers_all_directions(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];
    int n;

    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, ROOK);
    p.board[22] = MAKE_PIECE(0, PAWN); /* friendly blocker north */
    p.board[58] = MAKE_PIECE(1, PAWN); /* capturable blocker south */
    p.board[38] = MAKE_PIECE(0, PAWN); /* friendly blocker west */
    p.board[42] = MAKE_PIECE(1, PAWN); /* capturable blocker east */

    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);

    /* Rook destinations: 1 north, 2 south, 1 west, 2 east.
       The two friendly blocker pawns each add one pawn move. */
    assert(n == 8);
    assert(has_move(moves, n, 40, 31));
    assert(!has_move(moves, n, 40, 22));
    assert(!has_move(moves, n, 40, 13));
    assert(has_move(moves, n, 40, 49));
    assert(has_move(moves, n, 40, 58));
    assert(!has_move(moves, n, 40, 67));
    assert(has_move(moves, n, 40, 39));
    assert(!has_move(moves, n, 40, 38));
    assert(has_move(moves, n, 40, 41));
    assert(has_move(moves, n, 40, 42));
    assert(!has_move(moves, n, 40, 43));
}

static void test_bishop_blockers_all_diagonals(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];
    int n;

    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, BISHOP);
    p.board[30] = MAKE_PIECE(0, PAWN); /* friendly north-west blocker */
    p.board[50] = MAKE_PIECE(1, PAWN); /* capturable south-east blocker */

    n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);

    /* Bishop: 0 NW, 1 SE, 4 NE, 4 SW; the friendly pawn adds one move. */
    assert(n == 10);
    assert(!has_move(moves, n, 40, 30));
    assert(!has_move(moves, n, 40, 20));
    assert(has_move(moves, n, 40, 50));
    assert(!has_move(moves, n, 40, 60));
    assert(has_move(moves, n, 40, 32));
    assert(has_move(moves, n, 40, 24));
    assert(has_move(moves, n, 40, 16));
    assert(has_move(moves, n, 40, 8));
    assert(has_move(moves, n, 40, 48));
    assert(has_move(moves, n, 40, 56));
    assert(has_move(moves, n, 40, 64));
    assert(has_move(moves, n, 40, 72));
}

static void test_king_corner_boundary(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];
    empty_position(&p, 0);
    p.board[0] = MAKE_PIECE(0, KING);
    int n = generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES);
    assert(n == 3);
    assert(has_move(moves, n, 0, 1));
    assert(has_move(moves, n, 0, 9));
    assert(has_move(moves, n, 0, 10));
}

static void test_capacity(void)
{
    Position p;
    Move one[1] = {{77, 77, 0}};
    uint8_t saved_from;
    uint8_t saved_to;

    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, KING);
    assert(generate_pseudo_legal(&p, one, 1) == 8);
    saved_from = one[0].from;
    saved_to = one[0].to;

    assert(generate_pseudo_legal(&p, one, 0) == 8);
    assert(one[0].from == saved_from && one[0].to == saved_to);

    one[0].from = 77;
    one[0].to = 77;
    assert(generate_pseudo_legal(&p, NULL, 8) == 8);
    assert(generate_pseudo_legal(&p, one, -1) == 8);
    assert(one[0].from == 77 && one[0].to == 77);
}

static void test_move_generator_rejects_invalid_inputs(void)
{
    Position p;
    Move moves[SHOGI_MAX_MOVES];

    empty_position(&p, 0);
    p.board[4 * 9 + 4] = MAKE_PIECE(0, KING);
    assert(generate_pseudo_legal(NULL, moves, SHOGI_MAX_MOVES) == -1);

    p.side_to_move = 2;
    assert(generate_pseudo_legal(&p, moves, SHOGI_MAX_MOVES) == -1);
    assert(generate_pseudo_legal(&p, NULL, 0) == -1);
}

static void test_apply_simple_move(void)
{
    Position p;
    Move move = {58, 49, 0};

    position_start(&p);
    assert(position_apply_pseudo_legal_move(&p, move) == 1);
    assert(p.board[58] == EMPTY);
    assert(p.board[49] == MAKE_PIECE(0, PAWN));
    assert(p.side_to_move == 1);
    for (int i = 0; i < SHOGI_HAND_TYPES; ++i)
        assert(p.hand[0][i] == 0);
}

static void test_capture_demotes_into_mover_hand(void)
{
    static const uint8_t captured_kinds[] = {
        PAWN, LANCE, KNIGHT, SILVER, GOLD, BISHOP, ROOK,
        PRO_PAWN, PRO_LANCE, PRO_KNIGHT, PRO_SILVER, HORSE, DRAGON
    };
    static const uint8_t hand_kinds[] = {
        PAWN, LANCE, KNIGHT, SILVER, GOLD, BISHOP, ROOK,
        PAWN, LANCE, KNIGHT, SILVER, BISHOP, ROOK
    };

    for (int side = 0; side < 2; ++side) {
        for (size_t i = 0;
             i < sizeof(captured_kinds) / sizeof(captured_kinds[0]); ++i) {
            Position p;
            Move move = {40, (uint8_t)(side == 0 ? 41 : 39), 0};
            int hand_index = hand_kinds[i] - PAWN;

            empty_position(&p, side);
            p.board[40] = MAKE_PIECE(side, ROOK);
            p.board[move.to] = MAKE_PIECE(1 - side, captured_kinds[i]);

            assert(position_apply_pseudo_legal_move(&p, move) == 1);
            assert(p.board[40] == EMPTY);
            assert(p.board[move.to] == MAKE_PIECE(side, ROOK));
            assert(p.hand[side][hand_index] == 1);
            assert(p.side_to_move == (uint8_t)(1 - side));
            for (int h = 0; h < SHOGI_HAND_TYPES; ++h) {
                if (h != hand_index)
                    assert(p.hand[side][h] == 0);
            }
        }
    }
}

static void test_apply_rejects_invalid_moves_without_mutation(void)
{
    static const Move invalid_moves[] = {
        {40, 41, 0}, /* friendly occupied destination */
        {40, 49, 0}, /* pawn cannot move two ranks */
        {42, 33, 0}, /* empty source */
        {81, 72, 0}, /* source outside the board */
        {40, 40, 0}  /* zero-length move */
    };
    Position p;
    Position before;

    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, PAWN);
    p.board[41] = MAKE_PIECE(0, GOLD);

    for (size_t i = 0;
         i < sizeof(invalid_moves) / sizeof(invalid_moves[0]); ++i) {
        before = p;
        assert(position_apply_pseudo_legal_move(&p, invalid_moves[i]) == 0);
        assert(positions_equal(&p, &before));
    }

    p.side_to_move = 2;
    before = p;
    {
        Move move = {40, 31, 0};
        assert(position_apply_pseudo_legal_move(&p, move) == 0);
        assert(positions_equal(&p, &before));
    }

    assert(position_apply_pseudo_legal_move(NULL, invalid_moves[0]) == 0);
}

static void test_apply_rejects_king_capture_and_hand_overflow(void)
{
    Position p;
    Position before;
    Move move = {40, 41, 0};

    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, ROOK);
    p.board[41] = MAKE_PIECE(1, KING);
    before = p;
    assert(position_apply_pseudo_legal_move(&p, move) == 0);
    assert(positions_equal(&p, &before));

    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, ROOK);
    p.board[41] = MAKE_PIECE(1, PAWN);
    p.hand[0][PAWN - PAWN] = UINT8_MAX;
    before = p;
    assert(position_apply_pseudo_legal_move(&p, move) == 0);
    assert(positions_equal(&p, &before));
}

static void test_attack_direction_and_check(void)
{
    Position p;

    /* Black pawn attacks one rank toward rank 0. */
    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, PAWN);
    p.board[31] = MAKE_PIECE(1, KING);
    assert(position_is_square_attacked(&p, 31, 0) == 1);
    assert(position_in_check(&p, 1) == 1);

    /* White pawn attacks one rank toward rank 8. */
    empty_position(&p, 1);
    p.board[40] = MAKE_PIECE(1, PAWN);
    p.board[49] = MAKE_PIECE(0, KING);
    assert(position_is_square_attacked(&p, 49, 1) == 1);
    assert(position_in_check(&p, 0) == 1);

    /* A king outside the pawn's attack square is not in check. */
    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, PAWN);
    p.board[32] = MAKE_PIECE(1, KING);
    assert(position_is_square_attacked(&p, 32, 0) == 0);
    assert(position_in_check(&p, 1) == 0);
}

static void test_attack_sliders_and_blockers(void)
{
    Position p;

    /* A rook ray is stopped by the first occupied square. */
    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, ROOK);
    p.board[31] = MAKE_PIECE(1, PAWN);
    p.board[22] = MAKE_PIECE(1, KING);
    assert(position_is_square_attacked(&p, 22, 0) == 0);
    p.board[31] = EMPTY;
    assert(position_is_square_attacked(&p, 22, 0) == 1);
    assert(position_in_check(&p, 1) == 1);

    /* A bishop ray is also stopped by a blocker. */
    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, BISHOP);
    p.board[30] = MAKE_PIECE(1, PAWN);
    p.board[20] = MAKE_PIECE(1, KING);
    assert(position_is_square_attacked(&p, 20, 0) == 0);
    p.board[30] = EMPTY;
    assert(position_is_square_attacked(&p, 20, 0) == 1);
}

static void test_attack_jumps_and_lance_orientation(void)
{
    Position p;

    /* A knight jumps over an occupied intermediate square. */
    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, KNIGHT);
    p.board[31] = MAKE_PIECE(0, PAWN);
    p.board[21] = MAKE_PIECE(1, KING);
    assert(position_in_check(&p, 1) == 1);

    /* Black lance attacks forward only. */
    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, LANCE);
    p.board[31] = MAKE_PIECE(1, KING);
    assert(position_in_check(&p, 1) == 1);

    /* White lance attacks in the opposite direction. */
    empty_position(&p, 1);
    p.board[40] = MAKE_PIECE(1, LANCE);
    p.board[49] = MAKE_PIECE(0, KING);
    assert(position_in_check(&p, 0) == 1);
}

static void test_attack_validation_and_king_count(void)
{
    Position p;

    empty_position(&p, 0);
    assert(position_is_square_attacked(&p, -1, 0) == -1);
    assert(position_is_square_attacked(&p, 81, 0) == -1);
    assert(position_is_square_attacked(&p, 40, 2) == -1);
    assert(position_is_square_attacked(NULL, 40, 0) == -1);
    assert(position_in_check(&p, 2) == -1);
    assert(position_in_check(&p, 0) == -1); /* no Black king */

    p.board[0] = MAKE_PIECE(0, KING);
    p.board[8] = MAKE_PIECE(0, KING);
    assert(position_in_check(&p, 0) == -1); /* duplicate Black kings */

    p.board[8] = EMPTY;
    p.board[80] = MAKE_PIECE(1, KING);
    p.board[0] = EMPTY;
    assert(position_in_check(&p, 0) == -1); /* king still missing */
    assert(position_in_check(&p, 1) == 0);  /* White king is safe */
}

static void test_legal_move_accepts_safe_move(void)
{
    Position p;
    Move move = {58, 49, 0};

    position_start(&p);
    assert(position_apply_legal_move(&p, move) == 1);
    assert(p.board[58] == EMPTY);
    assert(p.board[49] == MAKE_PIECE(0, PAWN));
    assert(p.side_to_move == 1);
}

static void test_legal_move_rejects_exposed_king(void)
{
    Position p;
    Position before;
    Move expose_file = {40, 39, 0};

    empty_position(&p, 0);
    p.board[76] = MAKE_PIECE(0, KING);
    p.board[4] = MAKE_PIECE(1, ROOK);
    p.board[40] = MAKE_PIECE(0, GOLD);

    /* The gold currently blocks the rook's file to the Black king. */
    assert(position_in_check(&p, 0) == 0);
    before = p;
    assert(position_apply_legal_move(&p, expose_file) == 0);
    assert(positions_equal(&p, &before));

    /* The lower-level state transition is intentionally only pseudo-legal. */
    assert(position_apply_pseudo_legal_move(&p, expose_file) == 1);
    assert(position_in_check(&p, 0) == 1);
}

static void test_legal_move_can_resolve_check_by_blocking(void)
{
    Position p;
    Move block_rook_file = {68, 67, 0};

    empty_position(&p, 0);
    p.board[76] = MAKE_PIECE(0, KING);
    p.board[4] = MAKE_PIECE(1, ROOK);
    p.board[68] = MAKE_PIECE(0, GOLD);

    assert(position_in_check(&p, 0) == 1);
    assert(position_apply_legal_move(&p, block_rook_file) == 1);
    assert(p.board[68] == EMPTY);
    assert(p.board[67] == MAKE_PIECE(0, GOLD));
    assert(p.side_to_move == 1);
    assert(position_in_check(&p, 0) == 0);
}

static void test_legal_move_rejects_king_entering_attack(void)
{
    Position p;
    Position before;
    Move king_steps_into_pawn = {40, 31, 0};

    empty_position(&p, 0);
    p.board[40] = MAKE_PIECE(0, KING);
    p.board[22] = MAKE_PIECE(1, PAWN);

    /* The pawn attacks square 31, not the king's current square 40. */
    assert(position_in_check(&p, 0) == 0);
    assert(position_is_square_attacked(&p, 31, 1) == 1);
    before = p;
    assert(position_apply_legal_move(&p, king_steps_into_pawn) == 0);
    assert(positions_equal(&p, &before));
}

static void test_optional_promotions_for_both_sides(void)
{
    static const uint8_t kinds[2][6] = {
        {PAWN, LANCE, KNIGHT, SILVER, BISHOP, ROOK},
        {PAWN, LANCE, KNIGHT, SILVER, BISHOP, ROOK}
    };
    static const uint8_t promoted[6] = {
        PRO_PAWN, PRO_LANCE, PRO_KNIGHT,
        PRO_SILVER, HORSE, DRAGON
    };
    static const uint8_t from[2][6] = {
        {22, 22, 31, 22, 22, 22},
        {58, 58, 49, 58, 58, 58}
    };
    static const uint8_t to[2][6] = {
        {13, 13, 12, 13, 12, 13},
        {67, 67, 66, 67, 66, 67}
    };
    Position p;

    for (int side = 0; side < 2; ++side) {
        for (int i = 0; i < 6; ++i) {
            Move move = {from[side][i], to[side][i], 1};
            int king_square = side == 0 ? 80 : 0;

            empty_position(&p, side);
            p.board[king_square] = MAKE_PIECE(side, KING);
            p.board[move.from] = MAKE_PIECE(side, kinds[side][i]);

            assert(position_apply_legal_move(&p, move) == 1);
            assert(p.board[move.from] == EMPTY);
            assert(p.board[move.to] == MAKE_PIECE(side, promoted[i]));
            assert(p.side_to_move == (uint8_t)(1 - side));
        }
    }

    /* Promotion is optional while the piece still has a legal unpromoted move. */
    empty_position(&p, 0);
    p.board[80] = MAKE_PIECE(0, KING);
    p.board[22] = MAKE_PIECE(0, PAWN);
    {
        Move no_promotion = {22, 13, 0};
        assert(position_apply_legal_move(&p, no_promotion) == 1);
        assert(p.board[13] == MAKE_PIECE(0, PAWN));
    }
}

static void test_mandatory_promotion_both_sides(void)
{
    static const uint8_t kinds[3] = {PAWN, LANCE, KNIGHT};
    static const uint8_t promoted[3] = {PRO_PAWN, PRO_LANCE, PRO_KNIGHT};
    static const uint8_t from[2][3] = {
        {13, 13, 22},
        {67, 67, 58}
    };
    static const uint8_t to[2][3] = {
        {4, 4, 3},
        {76, 76, 75}
    };
    Position p;

    for (int side = 0; side < 2; ++side) {
        for (int i = 0; i < 3; ++i) {
            Move move = {from[side][i], to[side][i], 0};
            int king_square = side == 0 ? 80 : 0;

            empty_position(&p, side);
            p.board[king_square] = MAKE_PIECE(side, KING);
            p.board[move.from] = MAKE_PIECE(side, kinds[i]);

            {
                Position before = p;
                assert(position_apply_legal_move(&p, move) == 0);
                assert(positions_equal(&p, &before));
            }

            move.promote = 1;
            assert(position_apply_legal_move(&p, move) == 1);
            assert(p.board[move.to] == MAKE_PIECE(side, promoted[i]));
        }
    }
}

static void test_invalid_promotion_choices(void)
{
    Position p;
    Position before;

    /* A pawn outside both promotion zones cannot promote. */
    empty_position(&p, 0);
    p.board[80] = MAKE_PIECE(0, KING);
    p.board[40] = MAKE_PIECE(0, PAWN);
    {
        Move move = {40, 31, 1};
        before = p;
        assert(position_apply_legal_move(&p, move) == 0);
        assert(positions_equal(&p, &before));
    }

    /* Gold cannot promote. */
    empty_position(&p, 0);
    p.board[80] = MAKE_PIECE(0, KING);
    p.board[22] = MAKE_PIECE(0, GOLD);
    {
        Move move = {22, 13, 1};
        before = p;
        assert(position_apply_legal_move(&p, move) == 0);
        assert(positions_equal(&p, &before));
    }

    /* The pseudo-legal state-transition API does not accept promotion flags. */
    {
        Move move = {22, 13, 1};
        assert(position_apply_pseudo_legal_move(&p, move) == 0);
        assert(positions_equal(&p, &before));
    }

    /* Only the values 0 and 1 are valid promotion flags. */
    {
        Move move = {22, 13, 2};
        assert(position_apply_legal_move(&p, move) == 0);
        assert(positions_equal(&p, &before));
    }
}

static void test_drop_consumes_hand_and_changes_turn(void)
{
    Position p;
    Drop drop = {40, PAWN};
    Drop drops[SHOGI_MAX_MOVES];

    empty_position(&p, 0);
    p.board[80] = MAKE_PIECE(0, KING);
    p.board[0] = MAKE_PIECE(1, KING);
    p.hand[0][PAWN - PAWN] = 1;
    {
        int n = generate_pseudo_legal_drops(&p, drops, SHOGI_MAX_MOVES);
        assert(n > 0);
        assert(has_drop(drops, n, PAWN, 40));
    }
    assert(position_apply_drop_if_king_safe(&p, drop) == 1);
    assert(p.board[40] == MAKE_PIECE(0, PAWN));
    assert(p.hand[0][PAWN - PAWN] == 0);
    assert(p.side_to_move == 1);
}

static void test_drop_nifu_and_promoted_pawn_exception(void)
{
    Position p;
    Drop drops[SHOGI_MAX_MOVES];
    int n;

    empty_position(&p, 0);
    p.board[80] = MAKE_PIECE(0, KING);
    p.board[40] = MAKE_PIECE(0, PAWN);
    p.hand[0][PAWN - PAWN] = 1;
    n = generate_pseudo_legal_drops(&p, drops, SHOGI_MAX_MOVES);
    assert(!has_drop(drops, n, PAWN, 31)); /* same file: nifu */
    assert(has_drop(drops, n, PAWN, 30));  /* adjacent file is allowed */

    /* A promoted pawn on the file does not cause nifu. */
    p.board[40] = MAKE_PIECE(0, PRO_PAWN);
    n = generate_pseudo_legal_drops(&p, drops, SHOGI_MAX_MOVES);
    assert(has_drop(drops, n, PAWN, 31));

    /* An opponent's unpromoted pawn does not cause nifu for Black. */
    p.board[40] = MAKE_PIECE(1, PAWN);
    n = generate_pseudo_legal_drops(&p, drops, SHOGI_MAX_MOVES);
    assert(has_drop(drops, n, PAWN, 31));
}

static void test_drop_dead_rank_restrictions_both_sides(void)
{
    Position p;
    Drop drops[SHOGI_MAX_MOVES];
    int n;

    empty_position(&p, 0);
    p.board[80] = MAKE_PIECE(0, KING);
    p.hand[0][PAWN - PAWN] = 1;
    p.hand[0][LANCE - PAWN] = 1;
    p.hand[0][KNIGHT - PAWN] = 1;
    n = generate_pseudo_legal_drops(&p, drops, SHOGI_MAX_MOVES);
    assert(!has_drop(drops, n, PAWN, 4));
    assert(!has_drop(drops, n, LANCE, 4));
    assert(!has_drop(drops, n, KNIGHT, 4));
    assert(!has_drop(drops, n, KNIGHT, 13));
    assert(has_drop(drops, n, PAWN, 13));
    assert(has_drop(drops, n, KNIGHT, 22));

    empty_position(&p, 1);
    p.board[0] = MAKE_PIECE(1, KING);
    p.hand[1][PAWN - PAWN] = 1;
    p.hand[1][LANCE - PAWN] = 1;
    p.hand[1][KNIGHT - PAWN] = 1;
    n = generate_pseudo_legal_drops(&p, drops, SHOGI_MAX_MOVES);
    assert(!has_drop(drops, n, PAWN, 76));
    assert(!has_drop(drops, n, LANCE, 76));
    assert(!has_drop(drops, n, KNIGHT, 67));
    assert(!has_drop(drops, n, KNIGHT, 76));
    assert(has_drop(drops, n, PAWN, 67));
    assert(has_drop(drops, n, KNIGHT, 58));
}

static void test_drop_rejects_missing_hand_and_occupied_square(void)
{
    Position p;
    Position before;
    Drop drop = {40, PAWN};

    empty_position(&p, 0);
    p.board[80] = MAKE_PIECE(0, KING);
    before = p;
    assert(position_apply_drop_if_king_safe(&p, drop) == 0);
    assert(positions_equal(&p, &before));

    p.hand[0][PAWN - PAWN] = 1;
    p.board[40] = MAKE_PIECE(1, GOLD);
    before = p;
    assert(position_apply_drop_if_king_safe(&p, drop) == 0);
    assert(positions_equal(&p, &before));

    drop.kind = PRO_PAWN; /* promoted pieces cannot be dropped */
    p.board[40] = EMPTY;
    before = p;
    assert(position_apply_drop_if_king_safe(&p, drop) == 0);
    assert(positions_equal(&p, &before));
}

static void test_drop_must_preserve_king_safety_and_can_block_check(void)
{
    Position p;
    Position before;
    Drop block = {67, GOLD};
    Drop unrelated = {68, GOLD};

    empty_position(&p, 0);
    p.board[76] = MAKE_PIECE(0, KING);
    p.board[4] = MAKE_PIECE(1, ROOK);
    p.hand[0][GOLD - PAWN] = 1;
    assert(position_in_check(&p, 0) == 1);

    before = p;
    assert(position_apply_drop_if_king_safe(&p, unrelated) == 0);
    assert(positions_equal(&p, &before));

    assert(position_apply_drop_if_king_safe(&p, block) == 1);
    assert(p.board[67] == MAKE_PIECE(0, GOLD));
    assert(p.hand[0][GOLD - PAWN] == 0);
    assert(p.side_to_move == 1);
    assert(position_in_check(&p, 0) == 0);
}

static void test_uchifuzume_rejects_pawn_drop_mate(void)
{
    Position p;
    Position before;
    Drop mate = {10, PAWN};

    empty_position(&p, 0);
    p.board[80] = MAKE_PIECE(0, KING);
    p.board[1] = MAKE_PIECE(1, KING);
    p.board[18] = MAKE_PIECE(0, ROOK);
    p.board[19] = MAKE_PIECE(0, GOLD);
    p.board[20] = MAKE_PIECE(0, ROOK);
    p.hand[0][PAWN - PAWN] = 1;

    assert(position_in_check(&p, 1) == 0);
    before = p;
    assert(position_apply_drop_if_king_safe(&p, mate) == 0);
    assert(positions_equal(&p, &before));
}

static void test_pawn_drop_check_with_king_escape_is_allowed(void)
{
    Position p;
    Drop checking_pawn = {40, PAWN};
    Move king_escape = {31, 30, 0};

    empty_position(&p, 0);
    p.board[80] = MAKE_PIECE(0, KING);
    p.board[31] = MAKE_PIECE(1, KING);
    p.hand[0][PAWN - PAWN] = 1;

    assert(position_apply_drop_if_king_safe(&p, checking_pawn) == 1);
    assert(p.board[40] == MAKE_PIECE(0, PAWN));
    assert(position_in_check(&p, 1) == 1);

    /* The checking side must not classify every pawn check as mate. */
    assert(position_apply_legal_move(&p, king_escape) == 1);
    assert(p.board[30] == MAKE_PIECE(1, KING));
    assert(position_in_check(&p, 1) == 0);
}

static void test_checkmate_with_no_legal_response(void)
{
    Position p;

    empty_position(&p, 1);
    p.board[1] = MAKE_PIECE(1, KING);
    p.board[80] = MAKE_PIECE(0, KING);
    p.board[10] = MAKE_PIECE(0, PAWN);
    p.board[18] = MAKE_PIECE(0, ROOK);
    p.board[19] = MAKE_PIECE(0, GOLD);
    p.board[20] = MAKE_PIECE(0, ROOK);

    assert(position_in_check(&p, 1) == 1);
    assert(position_has_legal_move(&p) == 0);
    assert(position_is_checkmate(&p) == 1);
}

static void test_checked_position_with_legal_king_escape_is_not_mate(void)
{
    Position p;

    empty_position(&p, 1);
    p.board[31] = MAKE_PIECE(1, KING);
    p.board[80] = MAKE_PIECE(0, KING);
    p.board[40] = MAKE_PIECE(0, PAWN);

    assert(position_in_check(&p, 1) == 1);
    assert(position_has_legal_move(&p) == 1);
    assert(position_is_checkmate(&p) == 0);
}

static void test_checked_position_with_only_drop_evasion(void)
{
    Position p;

    empty_position(&p, 1);
    p.board[76] = MAKE_PIECE(1, KING);
    p.board[0] = MAKE_PIECE(0, KING);
    p.board[4] = MAKE_PIECE(0, ROOK);
    p.board[66] = MAKE_PIECE(1, PAWN);
    p.board[68] = MAKE_PIECE(1, PAWN);
    p.board[75] = MAKE_PIECE(1, PAWN);
    p.board[77] = MAKE_PIECE(1, PAWN);
    p.hand[1][GOLD - PAWN] = 1;

    assert(position_in_check(&p, 1) == 1);
    assert(position_has_legal_move(&p) == 1);
    assert(position_is_checkmate(&p) == 0);

    assert(position_apply_drop_if_king_safe(&p, (Drop){67, GOLD}) == 1);
    assert(position_in_check(&p, 1) == 0);
}

static void test_checkmate_query_invalid_positions(void)
{
    Position p;

    empty_position(&p, 0);
    assert(position_has_legal_move(NULL) == -1);
    assert(position_is_checkmate(NULL) == -1);
    assert(position_has_legal_move(&p) == -1);
    assert(position_is_checkmate(&p) == -1);

    p.board[80] = MAKE_PIECE(0, KING);
    p.side_to_move = 2;
    assert(position_has_legal_move(&p) == -1);
    assert(position_is_checkmate(&p) == -1);
}

static void test_sfen_start_position_matches_initializer(void)
{
    static const char sfen[] =
        "lnsgkgsnl/1r5b1/ppppppppp/9/9/9/"
        "PPPPPPPPP/1B5R1/LNSGKGSNL b - 1";
    Position expected;
    Position actual;

    position_start(&expected);
    assert(position_from_sfen(&actual, sfen) == 1);
    assert(positions_equal(&actual, &expected));
}

static void test_sfen_promotions_hands_and_side(void)
{
    Position p;
    static const char sfen[] =
        "4k4/9/9/9/4+P4/9/9/9/4K4 b P2r 42";

    assert(position_from_sfen(&p, sfen) == 1);
    assert(p.board[40] == MAKE_PIECE(0, PRO_PAWN));
    assert(p.hand[0][PAWN - PAWN] == 1);
    assert(p.hand[1][ROOK - PAWN] == 2);
    assert(p.side_to_move == 0);

    assert(position_from_sfen(&p,
        "4k4/9/9/9/9/9/9/9/4K4 w - 1") == 1);
    assert(p.side_to_move == 1);
}

static void test_sfen_rejects_malformed_input_without_mutation(void)
{
    static const char *invalid[] = {
        "4k4/9/9/9/9/9/9/9/9 b - 1",              /* missing Black king */
        "4k4/9/9/9/9/9/9/9/4KK3 b - 1",           /* duplicate Black king */
        "4k4/9/9/9/9/9/9/9/4K+G3 b - 1",          /* Gold cannot promote */
        "4k4/9/9/9/9/9/9/9/4K4 x - 1",            /* bad side */
        "4k4/9/9/9/9/9/9/9/4K4 b K 1",            /* king in hand */
        "4k4/9/9/9/9/9/9/9/4K4 b 0P 1",           /* zero hand count */
        "4k4/9/9/9/9/9/9/9/4K4 b 256P 1",         /* hand overflow */
        "4k4/9/9/9/9/9/9/9/4K4 b - 0",            /* zero move number */
        "4k4/9/9/9/9/9/9/8/4K4 b - 1",            /* short rank */
        "4k4/9/9/9/9/9/9/9/4K4 b - 1 extra"       /* extra field */
    };
    Position p;
    Position before;

    position_start(&p);
    for (size_t i = 0; i < sizeof(invalid) / sizeof(invalid[0]); ++i) {
        before = p;
        assert(position_from_sfen(&p, invalid[i]) == 0);
        assert(positions_equal(&p, &before));
    }
    assert(position_from_sfen(NULL, invalid[0]) == 0);
    assert(position_from_sfen(&p, NULL) == 0);
}

static void test_usi_board_move_and_promotion_notation(void)
{
    Position p;
    Move move = {56, 47, 0};
    Move promoted = {22, 13, 1};
    char text[6];

    assert(format_usi_move(move, text) == 1);
    assert(strcmp(text, "7g7f") == 0);
    assert(format_usi_move(promoted, text) == 1);
    assert(strcmp(text, "5c5b+") == 0);

    position_start(&p);
    assert(position_apply_usi_move(&p, "7g7f") == 1);
    assert(p.board[56] == EMPTY);
    assert(p.board[47] == MAKE_PIECE(0, PAWN));
    assert(p.side_to_move == 1);

    assert(position_apply_usi_move(&p, "3c3d") == 1);
    assert(p.board[24] == EMPTY);
    assert(p.board[33] == MAKE_PIECE(1, PAWN));
    assert(p.side_to_move == 0);

    assert(position_from_sfen(&p,
        "4k4/9/4P4/9/9/9/9/9/4K4 b - 1") == 1);
    assert(position_apply_usi_move(&p, "5c5b+") == 1);
    assert(p.board[22] == EMPTY);
    assert(p.board[13] == MAKE_PIECE(0, PRO_PAWN));
}

static void test_usi_drop_notation(void)
{
    Position p;
    Drop drop = {40, PAWN};
    char text[5];

    assert(format_usi_drop(drop, text) == 1);
    assert(strcmp(text, "P*5e") == 0);

    assert(position_from_sfen(&p,
        "4k4/9/9/9/9/9/9/9/4K4 b P 1") == 1);
    assert(position_apply_usi_move(&p, "P*5e") == 1);
    assert(p.board[40] == MAKE_PIECE(0, PAWN));
    assert(p.hand[0][PAWN - PAWN] == 0);
    assert(p.side_to_move == 1);
}

static void test_usi_invalid_moves_preserve_position(void)
{
    Position p;
    Position before;

    position_start(&p);
    {
        static const char *invalid[] = {
            "5a5a", "7g7g", "7g7f++", "P*5e", "xgxf"
        };
        for (size_t i = 0; i < sizeof(invalid) / sizeof(invalid[0]); ++i) {
            before = p;
            assert(position_apply_usi_move(&p, invalid[i]) == 0);
            assert(positions_equal(&p, &before));
        }
    }

    assert(position_from_sfen(&p,
        "4k4/9/9/9/9/9/9/9/4K4 b P 1") == 1);
    before = p;
    assert(position_apply_usi_move(&p, "P*5a") == 0);
    assert(positions_equal(&p, &before));

    {
        char text[6];
        assert(format_usi_move((Move){81, 1, 0}, text) == 0);
        assert(format_usi_move((Move){1, 1, 0}, text) == 0);
        assert(format_usi_move((Move){1, 2, 2}, text) == 0);
    }
    {
        char text[5];
        assert(format_usi_drop((Drop){81, PAWN}, text) == 0);
        assert(format_usi_drop((Drop){1, KING}, text) == 0);
    }
}

static uint32_t test_random_next(uint32_t *state)
{
    *state = *state * UINT32_C(1664525) + UINT32_C(1013904223);
    return *state;
}

static int unpromoted_material_kind(int kind)
{
    switch (kind) {
    case PRO_PAWN: return PAWN;
    case PRO_LANCE: return LANCE;
    case PRO_KNIGHT: return KNIGHT;
    case PRO_SILVER: return SILVER;
    case HORSE: return BISHOP;
    case DRAGON: return ROOK;
    default: return kind;
    }
}

static void assert_standard_material_inventory(const Position *p)
{
    static const int expected[SHOGI_HAND_TYPES] = {
        18, 4, 4, 4, 4, 2, 2
    };
    int totals[SHOGI_HAND_TYPES] = {0};
    int kings[2] = {0, 0};

    for (int square = 0; square < SHOGI_SQUARES; ++square) {
        uint8_t piece = p->board[square];
        int kind;

        if (piece == EMPTY)
            continue;
        kind = unpromoted_material_kind(PIECE_KIND(piece));
        if (kind == KING) {
            ++kings[PIECE_SIDE(piece)];
        } else {
            assert(kind >= PAWN && kind <= ROOK);
            ++totals[kind - PAWN];
        }
    }

    for (int side = 0; side < 2; ++side)
        for (int kind = 0; kind < SHOGI_HAND_TYPES; ++kind)
            totals[kind] += p->hand[side][kind];

    assert(kings[0] == 1);
    assert(kings[1] == 1);
    for (int kind = 0; kind < SHOGI_HAND_TYPES; ++kind)
        assert(totals[kind] == expected[kind]);
}

static int apply_seeded_legal_action(Position *p, uint32_t *random_state,
                                     int *captures, int *promotions,
                                     int *drops_made)
{
    Move moves[SHOGI_MAX_MOVES];
    Drop drops[SHOGI_MAX_MOVES];
    int count;
    int drop_count;
    int drops_tried_first = 0;

    drop_count = generate_pseudo_legal_drops(p, drops, SHOGI_MAX_MOVES);
    if (drop_count < 0 || drop_count > SHOGI_MAX_MOVES)
        return 0;

    if (drop_count > 0 && (test_random_next(random_state) & 3U) == 0) {
        int first_drop = (int)(test_random_next(random_state) %
                               (uint32_t)drop_count);
        drops_tried_first = 1;
        for (int offset = 0; offset < drop_count; ++offset) {
            Drop candidate = drops[(first_drop + offset) % drop_count];
            Position next = *p;
            if (position_apply_drop_if_king_safe(&next, candidate)) {
                *p = next;
                ++*drops_made;
                return 1;
            }
        }
    }

    count = generate_pseudo_legal(p, moves, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;

    if (count > 0) {
        int first = (int)(test_random_next(random_state) % (uint32_t)count);
        for (int offset = 0; offset < count; ++offset) {
            Move candidate = moves[(first + offset) % count];
            int captured = p->board[candidate.to] != EMPTY;
            int promote_first = (int)(test_random_next(random_state) & 1U);

            for (int attempt = 0; attempt < 2; ++attempt) {
                Position next = *p;
                candidate.promote = (uint8_t)(attempt == 0
                    ? promote_first : 1 - promote_first);
                if (position_apply_legal_move(&next, candidate)) {
                    *p = next;
                    if (captured)
                        ++*captures;
                    if (candidate.promote)
                        ++*promotions;
                    return 1;
                }
            }
        }
    }

    if (drop_count > 0 && !drops_tried_first) {
        int first = (int)(test_random_next(random_state) %
                          (uint32_t)drop_count);
        for (int offset = 0; offset < drop_count; ++offset) {
            Drop candidate = drops[(first + offset) % drop_count];
            Position next = *p;
            if (position_apply_drop_if_king_safe(&next, candidate)) {
                *p = next;
                ++*drops_made;
                return 1;
            }
        }
    }

    return 0;
}

static void test_seeded_multi_ply_state_integrity(void)
{
    Position p;
    uint32_t random_state = UINT32_C(0x192168);
    int captures = 0;
    int promotions = 0;
    int drops_made = 0;
    int plies = 0;

    position_start(&p);
    assert_standard_material_inventory(&p);
#ifdef MINI_SHOGI_DIRECT_ATTACK
    verify_direct_attack_equivalence(&p);
#endif

    for (int ply = 0; ply < 256; ++ply) {
        uint8_t side_before = p.side_to_move;
        if (!apply_seeded_legal_action(&p, &random_state,
                                       &captures, &promotions, &drops_made))
            break;

        ++plies;
        assert(p.side_to_move == (uint8_t)(1 - side_before));
        assert_standard_material_inventory(&p);
        assert(position_in_check(&p, 0) >= 0);
        assert(position_in_check(&p, 1) >= 0);
#ifdef MINI_SHOGI_DIRECT_ATTACK
        if ((ply & 7) == 7)
            verify_direct_attack_equivalence(&p);
#endif
    }

    /* Confirm that this was a multi-ply exercise, not just the opening move. */
    printf("Seeded playout: %d plies, %d captures, %d promotions, %d drops.\\n",
           plies, captures, promotions, drops_made);
    assert(plies >= 24);
    assert(captures > 0);
    assert(promotions > 0);
    assert(drops_made > 0);
}

int main(void)
{
    test_start_position();
    test_pawn_and_orientation();
    test_knight_and_silver();
    test_silver_and_gold_both_sides();
    test_promoted_minors_both_sides();
    test_lance_and_knight_both_sides();
    test_dead_rank_movement_limits();
    test_sliding_and_blockers();
    test_rook_blockers_all_directions();
    test_bishop_blockers_all_diagonals();
    test_king_corner_boundary();
    test_promoted_gold_movement_and_king();
    test_lance_gold_horse_dragon();
    test_capacity();
    test_move_generator_rejects_invalid_inputs();
    test_apply_simple_move();
    test_capture_demotes_into_mover_hand();
    test_apply_rejects_invalid_moves_without_mutation();
    test_apply_rejects_king_capture_and_hand_overflow();
    test_attack_direction_and_check();
    test_attack_sliders_and_blockers();
    test_attack_jumps_and_lance_orientation();
    test_attack_validation_and_king_count();
    test_legal_move_accepts_safe_move();
    test_legal_move_rejects_exposed_king();
    test_legal_move_can_resolve_check_by_blocking();
    test_legal_move_rejects_king_entering_attack();
    test_optional_promotions_for_both_sides();
    test_mandatory_promotion_both_sides();
    test_invalid_promotion_choices();
    test_drop_consumes_hand_and_changes_turn();
    test_drop_nifu_and_promoted_pawn_exception();
    test_drop_dead_rank_restrictions_both_sides();
    test_drop_rejects_missing_hand_and_occupied_square();
    test_drop_must_preserve_king_safety_and_can_block_check();
    test_uchifuzume_rejects_pawn_drop_mate();
    test_pawn_drop_check_with_king_escape_is_allowed();
    test_checkmate_with_no_legal_response();
    test_checked_position_with_legal_king_escape_is_not_mate();
    test_checked_position_with_only_drop_evasion();
    test_checkmate_query_invalid_positions();
    test_sfen_start_position_matches_initializer();
    test_sfen_promotions_hands_and_side();
    test_sfen_rejects_malformed_input_without_mutation();
    test_usi_board_move_and_promotion_notation();
    test_usi_drop_notation();
    test_usi_invalid_moves_preserve_position();
    test_seeded_multi_ply_state_integrity();
    puts("All tests passed.");
    return 0;
}
