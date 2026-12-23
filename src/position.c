#include "shogi.h"

#include <stddef.h>

void position_start(Position *p)
{
#ifndef MINI_SHOGI_STARTPOS_STATIC_TABLE
    static const uint8_t back_rank[9] = {
        LANCE, KNIGHT, SILVER, GOLD, KING, GOLD, SILVER, KNIGHT, LANCE
    };
#ifdef MINI_SHOGI_STARTPOS_COMPACT_TABLES
    static const uint8_t hand_rank[9] = {
        0, ROOK, 0, 0, 0, 0, 0, BISHOP, 0
    };
#else
    static const uint8_t white_hand_rank[9] = {
        0, ROOK, 0, 0, 0, 0, 0, BISHOP, 0
    };
    static const uint8_t black_hand_rank[9] = {
        0, BISHOP, 0, 0, 0, 0, 0, ROOK, 0
    };
#endif
#endif

#ifndef MINI_SHOGI_STARTPOS_ZERO_BSS
    /* General-purpose callers may pass an uninitialized Position. */
#ifndef MINI_SHOGI_STARTPOS_STATIC_TABLE
#ifdef MINI_SHOGI_PACKED_BOARD
    for (size_t i = 0; i < sizeof p->board; ++i)
        p->board[i] = 0;
#else
    for (int i = 0; i < SHOGI_SQUARES; ++i)
        BOARD_SET(p, i, EMPTY);
#endif
#endif
    for (int side = 0; side < 2; ++side)
        for (int i = 0; i < SHOGI_HAND_TYPES; ++i)
            p->hand[side][i] = 0;
#endif

#ifdef MINI_SHOGI_STARTPOS_STATIC_TABLE
    {
        static const uint8_t initial_board[SHOGI_SQUARES] = {
            MAKE_PIECE(1, LANCE), MAKE_PIECE(1, KNIGHT), MAKE_PIECE(1, SILVER),
            MAKE_PIECE(1, GOLD), MAKE_PIECE(1, KING), MAKE_PIECE(1, GOLD),
            MAKE_PIECE(1, SILVER), MAKE_PIECE(1, KNIGHT), MAKE_PIECE(1, LANCE),
            EMPTY, MAKE_PIECE(1, ROOK), EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
            MAKE_PIECE(1, BISHOP), EMPTY,
            MAKE_PIECE(1, PAWN), MAKE_PIECE(1, PAWN), MAKE_PIECE(1, PAWN),
            MAKE_PIECE(1, PAWN), MAKE_PIECE(1, PAWN), MAKE_PIECE(1, PAWN),
            MAKE_PIECE(1, PAWN), MAKE_PIECE(1, PAWN), MAKE_PIECE(1, PAWN),
            EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
            EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
            EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
            MAKE_PIECE(0, PAWN), MAKE_PIECE(0, PAWN), MAKE_PIECE(0, PAWN),
            MAKE_PIECE(0, PAWN), MAKE_PIECE(0, PAWN), MAKE_PIECE(0, PAWN),
            MAKE_PIECE(0, PAWN), MAKE_PIECE(0, PAWN), MAKE_PIECE(0, PAWN),
            EMPTY, MAKE_PIECE(0, BISHOP), EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
            MAKE_PIECE(0, ROOK), EMPTY,
            MAKE_PIECE(0, LANCE), MAKE_PIECE(0, KNIGHT), MAKE_PIECE(0, SILVER),
            MAKE_PIECE(0, GOLD), MAKE_PIECE(0, KING), MAKE_PIECE(0, GOLD),
            MAKE_PIECE(0, SILVER), MAKE_PIECE(0, KNIGHT), MAKE_PIECE(0, LANCE)
        };
        for (int square = 0; square < SHOGI_SQUARES; ++square)
            BOARD_SET(p, square, initial_board[square]);
    }
#else
    /* Board index = rank * 9 + file. Black starts at the bottom. */
    for (int file = 0; file < 9; ++file) {
        /* back_rank is palindromic, so both camps use the same index. */
        BOARD_SET(p, file, MAKE_PIECE(1, back_rank[file]));
#ifdef MINI_SHOGI_STARTPOS_COMPACT_TABLES
        {
            uint8_t white_hand = hand_rank[file];
            uint8_t black_hand = hand_rank[8 - file];
            BOARD_SET(p, 9 + file, white_hand
                ? MAKE_PIECE(1, white_hand) : EMPTY);
            BOARD_SET(p, 7 * 9 + file, black_hand
                ? MAKE_PIECE(0, black_hand) : EMPTY);
        }
#else
        BOARD_SET(p, 9 + file, white_hand_rank[file]
            ? MAKE_PIECE(1, white_hand_rank[file]) : EMPTY);
        BOARD_SET(p, 7 * 9 + file, black_hand_rank[file]
            ? MAKE_PIECE(0, black_hand_rank[file]) : EMPTY);
#endif
        BOARD_SET(p, 2 * 9 + file, MAKE_PIECE(1, PAWN));
        BOARD_SET(p, 6 * 9 + file, MAKE_PIECE(0, PAWN));
        BOARD_SET(p, 8 * 9 + file, MAKE_PIECE(0, back_rank[file]));
    }
#endif

    p->side_to_move = 0;
#ifdef MINI_SHOGI_CACHED_KINGS
    p->king_square[0] = 76; /* Black king: 9i */
    p->king_square[1] = 4;  /* White king: 5a */
#endif
#ifndef MINI_SHOGI_NO_MOVE_NUMBER
    p->move_number = 1;
#endif
}

/* Return the hand-array index for a captured piece after demotion. */
static int captured_hand_index(uint8_t piece)
{
#ifdef MINI_SHOGI_TABLE_CAPTURE_MAP
    static const int8_t hand_index[16] = {
        -1, 0, 1, 2, 3, 4, 5, 6,
        -1, 0, 1, 2, 3, 5, 6, -1
    };
    return hand_index[PIECE_KIND(piece)];
#else
    int kind = PIECE_KIND(piece);

    switch (kind) {
    case PRO_PAWN: kind = PAWN; break;
    case PRO_LANCE: kind = LANCE; break;
    case PRO_KNIGHT: kind = KNIGHT; break;
    case PRO_SILVER: kind = SILVER; break;
    case HORSE: kind = BISHOP; break;
    case DRAGON: kind = ROOK; break;
    default: break;
    }

    if (kind >= PAWN && kind <= ROOK)
        return kind - PAWN;
    return -1;
#endif
}

int position_apply_pseudo_legal_move(Position *p, Move move)
{
#ifndef MINI_SHOGI_TRUST_GENERATED_MOVES
    Move generated[SHOGI_MAX_MOVES];
    int move_count;
    int found = 0;
#endif
#ifndef MINI_SHOGI_TRUST_GENERATED_MOVES
    Position next;
#endif
    int hand_index = 0;
    uint8_t moving_piece;
    uint8_t captured_piece;

#ifndef MINI_SHOGI_TRUST_GENERATED_MOVES
    if (p == NULL || p->side_to_move > 1 || move.promote != 0)
        return 0;
#ifndef MINI_SHOGI_NO_MOVE_NUMBER
    if (p->move_number == UINT32_MAX)
        return 0;
#endif
    if (move.from >= SHOGI_SQUARES || move.to >= SHOGI_SQUARES ||
        move.from == move.to)
        return 0;
#endif

    moving_piece = BOARD_GET(p, move.from);
#ifndef MINI_SHOGI_TRUST_GENERATED_MOVES
    if (moving_piece == EMPTY ||
        PIECE_SIDE(moving_piece) != p->side_to_move)
        return 0;
#endif

#ifndef MINI_SHOGI_TRUST_GENERATED_MOVES
    /* Require the exact move to be present in the pseudo-legal generator. */
    move_count = generate_pseudo_legal(p, generated, SHOGI_MAX_MOVES);
    if (move_count < 0 || move_count > SHOGI_MAX_MOVES)
        return 0;
    for (int i = 0; i < move_count; ++i) {
        if (generated[i].from == move.from &&
            generated[i].to == move.to) {
            found = 1;
            break;
        }
    }
    if (!found)
        return 0;
#endif

    captured_piece = BOARD_GET(p, move.to);
    if (captured_piece != EMPTY) {
        /* In legal Shogi, a king is checked/mated, never captured as a move. */
        if (PIECE_KIND(captured_piece) == KING)
            return 0;
        hand_index = captured_hand_index(captured_piece);
        if (hand_index < 0 ||
            p->hand[p->side_to_move][hand_index] == UINT8_MAX)
            return 0;
    }

#ifdef MINI_SHOGI_TRUST_GENERATED_MOVES
    /* All rejectable conditions were checked above. This private build
       receives only generated moves, so commit directly without a second
       rollback copy. */
    if (captured_piece != EMPTY)
        ++p->hand[p->side_to_move][hand_index];
    BOARD_SET(p, move.to, moving_piece);
    BOARD_SET(p, move.from, EMPTY);
#ifdef MINI_SHOGI_CACHED_KINGS
    if (PIECE_KIND(moving_piece) == KING)
        p->king_square[p->side_to_move] = move.to;
#endif
    p->side_to_move = (uint8_t)(1 - p->side_to_move);
#else
    /* Commit only after every validation has succeeded. */
    next = *p;
    if (captured_piece != EMPTY)
        ++next.hand[next.side_to_move][hand_index];
    BOARD_SET(&next, move.to, moving_piece);
    BOARD_SET(&next, move.from, EMPTY);
#ifdef MINI_SHOGI_CACHED_KINGS
    if (PIECE_KIND(moving_piece) == KING)
        next.king_square[next.side_to_move] = move.to;
#endif
    next.side_to_move = (uint8_t)(1 - next.side_to_move);
#ifndef MINI_SHOGI_NO_MOVE_NUMBER
    ++next.move_number;
#endif
    *p = next;
#endif
    return 1;
}

#ifdef MINI_SHOGI_DIRECT_ATTACK
static int attack_ray_clear(const Position *p, int from, int target,
                            int step_rank, int step_file)
{
    int rank = from / 9;
    int file = from % 9;
    int target_rank = target / 9;
    int target_file = target % 9;

    for (;;) {
        rank += step_rank;
        file += step_file;
        if (rank == target_rank && file == target_file)
            return 1;
        if (BOARD_GET(p, rank * 9 + file) != EMPTY)
            return 0;
    }
}

static int piece_attacks_square(const Position *p, int from, int target,
                                int side, int kind)
{
    int dr = target / 9 - from / 9;
    int df = target % 9 - from % 9;
    int ar = dr < 0 ? -dr : dr;
    int af = df < 0 ? -df : df;
    int forward = side ? 1 : -1;
    int gold = kind == GOLD ||
               (kind >= PRO_PAWN && kind <= PRO_SILVER);

    if (kind == PAWN)
        return dr == forward && df == 0;
    if (kind == LANCE)
        return df == 0 && dr * forward > 0 &&
               attack_ray_clear(p, from, target, forward, 0);
    if (kind == KNIGHT)
        return dr == 2 * forward && af == 1;
    if (kind == SILVER)
        return (dr == forward && af <= 1) ||
               (dr == -forward && af == 1);
    if (gold)
        return (dr == forward && af <= 1) ||
               (dr == 0 && af == 1) ||
               (dr == -forward && df == 0);
    if (kind == KING)
        return ar <= 1 && af <= 1 && (ar != 0 || af != 0);
    if (kind == BISHOP || kind == HORSE) {
        if (ar != 0 && ar == af &&
            attack_ray_clear(p, from, target,
                             dr < 0 ? -1 : 1, df < 0 ? -1 : 1))
            return 1;
        return kind == HORSE && ((ar == 1 && df == 0) ||
                                 (af == 1 && dr == 0));
    }
    if (kind == ROOK || kind == DRAGON) {
        if (((dr == 0 && af != 0) || (df == 0 && ar != 0)) &&
            attack_ray_clear(p, from, target,
                             (dr > 0) - (dr < 0),
                             (df > 0) - (df < 0)))
            return 1;
        return kind == DRAGON && ar == 1 && af == 1;
    }
    return 0;
}

int position_is_square_attacked(const Position *p, int square, int by_side)
{
    if (p == NULL || square < 0 || square >= SHOGI_SQUARES ||
        (by_side != 0 && by_side != 1))
        return -1;

    for (int from = 0; from < SHOGI_SQUARES; ++from) {
        uint8_t piece = BOARD_GET(p, from);
        if (piece != EMPTY && PIECE_SIDE(piece) == by_side &&
            piece_attacks_square(p, from, square, by_side,
                                 PIECE_KIND(piece)))
            return 1;
    }
    return 0;
}
#else
int position_is_square_attacked(const Position *p, int square, int by_side)
{
    Position probe;
    Move moves[SHOGI_MAX_MOVES];
    int count;

    if (p == NULL || square < 0 || square >= SHOGI_SQUARES ||
        (by_side != 0 && by_side != 1))
        return -1;

    /*
     * Clear the target occupant so the attack generator can include the
     * target square even when it currently contains a friendly piece.
     * This does not change any intervening blocker.
     */
    probe = *p;
    BOARD_SET(&probe, square, EMPTY);
    probe.side_to_move = (uint8_t)by_side;

    count = generate_pseudo_legal(&probe, moves, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return -1;

    for (int i = 0; i < count; ++i)
        if (moves[i].to == square)
            return 1;
    return 0;
}

#endif

int position_in_check(const Position *p, int side)
{
#ifdef MINI_SHOGI_CACHED_KINGS
    int king_square;
#else
    int king_square = -1;
#endif

    if (p == NULL || (side != 0 && side != 1))
        return -1;

#ifdef MINI_SHOGI_CACHED_KINGS
    king_square = p->king_square[side];
    if (king_square >= SHOGI_SQUARES)
        return -1;
#else
    for (int square = 0; square < SHOGI_SQUARES; ++square) {
        uint8_t piece = BOARD_GET(p, square);
#ifdef MINI_SHOGI_EQUAL_PIECE_TESTS
        if (piece == MAKE_PIECE(side, KING)) {
#else
        if (piece != EMPTY &&
            PIECE_SIDE(piece) == side &&
            PIECE_KIND(piece) == KING) {
#endif
            if (king_square >= 0)
                return -1;
            king_square = square;
        }
    }

    if (king_square < 0)
        return -1;
#endif

    return position_is_square_attacked(p, king_square, 1 - side);
}

static int promoted_kind_for(int kind)
{
#ifdef MINI_SHOGI_TABLE_PROMOTION_MAP
    static const uint8_t promoted_kind[16] = {
        0, PRO_PAWN, PRO_LANCE, PRO_KNIGHT,
        PRO_SILVER, 0, HORSE, DRAGON,
        0, 0, 0, 0, 0, 0, 0, 0
    };
    return promoted_kind[kind & 15];
#else
    switch (kind) {
    case PAWN: return PRO_PAWN;
    case LANCE: return PRO_LANCE;
    case KNIGHT: return PRO_KNIGHT;
    case SILVER: return PRO_SILVER;
    case BISHOP: return HORSE;
    case ROOK: return DRAGON;
    default: return 0;
    }
#endif
}

static int in_promotion_zone(int side, int square)
{
#ifdef MINI_SHOGI_FLAT_RANK_TESTS
    return side == 0 ? square < 27 : square >= 54;
#else
    int rank = square / 9;
    return side == 0 ? rank <= 2 : rank >= 6;
#endif
}

static int promotion_is_mandatory(int side, int kind, int to)
{
#ifdef MINI_SHOGI_FLAT_RANK_TESTS
    if (kind == PAWN || kind == LANCE)
        return side == 0 ? to < 9 : to >= 72;
    if (kind == KNIGHT)
        return side == 0 ? to < 18 : to >= 63;
#else
    int rank = to / 9;
    if (kind == PAWN || kind == LANCE)
        return side == 0 ? rank == 0 : rank == 8;
    if (kind == KNIGHT)
        return side == 0 ? rank <= 1 : rank >= 7;
#endif
    return 0;
}

int position_apply_legal_move(Position *p, Move move)
{
#ifndef MINI_SHOGI_INPLACE_LEGAL_MOVE
    Position next;
#endif
    Move plain_move;
    int moving_side;
    int moving_kind;
    int promoted_kind;
    uint8_t moving_piece;

#ifdef MINI_SHOGI_TRUST_GENERATED_MOVES
    /* Snapshot-only build: all moves originate in generate_pseudo_legal. */
    if (move.promote > 1)
        return 0;
    moving_side = p->side_to_move;
    moving_piece = BOARD_GET(p, move.from);
#else
    if (p == NULL || p->side_to_move > 1 || move.promote > 1)
        return 0;
    if (move.from >= SHOGI_SQUARES || move.to >= SHOGI_SQUARES ||
        move.from == move.to)
        return 0;

    moving_side = p->side_to_move;
    moving_piece = BOARD_GET(p, move.from);
    if (moving_piece == EMPTY || PIECE_SIDE(moving_piece) != moving_side)
        return 0;
#endif

    moving_kind = PIECE_KIND(moving_piece);
    promoted_kind = promoted_kind_for(moving_kind);

    if (move.promote) {
        if (promoted_kind == 0 ||
            (!in_promotion_zone(moving_side, move.from) &&
             !in_promotion_zone(moving_side, move.to)))
            return 0;
    } else if (promotion_is_mandatory(moving_side, moving_kind, move.to)) {
        return 0;
    }

#ifdef MINI_SHOGI_INPLACE_LEGAL_MOVE
    {
        uint8_t captured_piece = BOARD_GET(p, move.to);
        int captured_index = captured_piece == EMPTY
            ? -1 : captured_hand_index(captured_piece);

        plain_move = move;
        plain_move.promote = 0;
        if (!position_apply_pseudo_legal_move(p, plain_move))
            return 0;

        if (move.promote)
            BOARD_SET(p, move.to, MAKE_PIECE(moving_side, promoted_kind));

        /* Roll back only the fields touched by a rejected board move. */
        if (position_in_check(p, moving_side) != 0) {
            BOARD_SET(p, move.from, moving_piece);
            BOARD_SET(p, move.to, captured_piece);
#ifdef MINI_SHOGI_CACHED_KINGS
            if (moving_kind == KING)
                p->king_square[moving_side] = move.from;
#endif
            p->side_to_move = (uint8_t)moving_side;
            if (captured_index >= 0)
                --p->hand[moving_side][captured_index];
#ifndef MINI_SHOGI_NO_MOVE_NUMBER
            --p->move_number;
#endif
            return 0;
        }
        return 1;
    }
#else
    next = *p;
    plain_move = move;
    plain_move.promote = 0;
    if (!position_apply_pseudo_legal_move(&next, plain_move))
        return 0;

    if (move.promote)
        BOARD_SET(&next, move.to, MAKE_PIECE(moving_side, promoted_kind));

    /* Reject both self-check and invalid king state. */
    if (position_in_check(&next, moving_side) != 0)
        return 0;

    *p = next;
    return 1;
#endif
}

int position_drop_is_pseudo_legal(const Position *p, int side,
                                int kind, int square)
{
#ifndef MINI_SHOGI_FLAT_RANK_TESTS
    int rank = square / 9;
#endif
    int file = square % 9;

    if (kind < PAWN || kind > ROOK)
        return 0;
    if (p->hand[side][kind - PAWN] == 0 || BOARD_GET(p, square) != EMPTY)
        return 0;

#ifdef MINI_SHOGI_FLAT_RANK_TESTS
    if ((kind == PAWN || kind == LANCE) &&
        ((side == 0 && square < 9) || (side == 1 && square >= 72)))
        return 0;
    if (kind == KNIGHT &&
        ((side == 0 && square < 18) || (side == 1 && square >= 63)))
        return 0;
#else
    if ((kind == PAWN || kind == LANCE) &&
        ((side == 0 && rank == 0) || (side == 1 && rank == 8)))
        return 0;
    if (kind == KNIGHT &&
        ((side == 0 && rank <= 1) || (side == 1 && rank >= 7)))
        return 0;
#endif

    if (kind == PAWN) {
        for (int r = 0; r < 9; ++r) {
            uint8_t piece = BOARD_GET(p, r * 9 + file);
#ifdef MINI_SHOGI_EQUAL_PIECE_TESTS
            if (piece == MAKE_PIECE(side, PAWN))
#else
            if (piece != EMPTY &&
                PIECE_SIDE(piece) == side &&
                PIECE_KIND(piece) == PAWN)
#endif
                return 0;
        }
    }
    return 1;
}

int generate_pseudo_legal_drops(const Position *p, Drop *out, int capacity)
{
    int count = 0;

    if (p == NULL || p->side_to_move > 1)
        return -1;
#ifdef MINI_SHOGI_FIXED_DROP_CAPACITY
    /* Tiny standard-start profile always passes a non-null 523-entry array.
       The proven maximum drop-candidate count is exactly 523. */
    (void)capacity;
#else
    if (capacity < 0 || out == NULL)
        capacity = 0;
#endif

    for (int kind = PAWN; kind <= ROOK; ++kind) {
        if (p->hand[p->side_to_move][kind - PAWN] == 0)
            continue;
        for (int square = 0; square < SHOGI_SQUARES; ++square) {
            if (!position_drop_is_pseudo_legal(p, p->side_to_move, kind, square))
                continue;
#ifdef MINI_SHOGI_FIXED_DROP_CAPACITY
            out[count].to = (uint8_t)square;
            out[count].kind = (uint8_t)kind;
#else
            if (count < capacity) {
                out[count].to = (uint8_t)square;
                out[count].kind = (uint8_t)kind;
            }
#endif
            ++count;
        }
    }
    return count;
}


/*
 * A pawn attacks only the immediately adjacent square in front of it.
 * A drop cannot capture that pawn or interpose on this direct attack, so
 * only board moves can answer a check caused by a pawn drop.
 */
static int side_has_legal_board_reply(const Position *p)
{
    Move moves[SHOGI_MAX_MOVES];
    int count = generate_pseudo_legal(p, moves, SHOGI_MAX_MOVES);

    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;

    for (int i = 0; i < count; ++i) {
        Position reply = *p;
        Move candidate = moves[i];

        candidate.promote = 0;
        if (position_apply_legal_move(&reply, candidate))
            return 1;

        /* Check the promotion alternative, including mandatory promotion. */
        reply = *p;
        candidate.promote = 1;
        if (position_apply_legal_move(&reply, candidate))
            return 1;
    }
    return 0;
}

int position_apply_drop_if_king_safe(Position *p, Drop drop)
{
#ifndef MINI_SHOGI_INPLACE_LEGAL_DROP
    Position next;
#endif
    int side;

    if (p == NULL || p->side_to_move > 1)
        return 0;
#ifndef MINI_SHOGI_NO_MOVE_NUMBER
    if (p->move_number == UINT32_MAX)
        return 0;
#endif

    side = p->side_to_move;
#ifdef MINI_SHOGI_TRUST_GENERATED_DROPS
    if (drop.to >= SHOGI_SQUARES)
        return 0;
#else
    if (drop.to >= SHOGI_SQUARES ||
        !position_drop_is_pseudo_legal(p, side, drop.kind, drop.to))
        return 0;
#endif

#ifdef MINI_SHOGI_INPLACE_LEGAL_DROP
    --p->hand[side][drop.kind - PAWN];
    BOARD_SET(p, drop.to, MAKE_PIECE(side, drop.kind));
    p->side_to_move = (uint8_t)(1 - side);
#ifndef MINI_SHOGI_NO_MOVE_NUMBER
    ++p->move_number;
#endif

#ifdef MINI_SHOGI_DROP_SINGLE_ROLLBACK
    {
        int reject = position_in_check(p, side) != 0;
        if (!reject && drop.kind == PAWN) {
            int defender_check = position_in_check(p, 1 - side);
            reject = defender_check < 0 ||
                     (defender_check == 1 && !side_has_legal_board_reply(p));
        }
        if (reject) {
            ++p->hand[side][drop.kind - PAWN];
            BOARD_SET(p, drop.to, EMPTY);
            p->side_to_move = (uint8_t)side;
#ifndef MINI_SHOGI_NO_MOVE_NUMBER
            --p->move_number;
#endif
            return 0;
        }
    }
#else
    if (position_in_check(p, side) != 0) {
        ++p->hand[side][drop.kind - PAWN];
        BOARD_SET(p, drop.to, EMPTY);
        p->side_to_move = (uint8_t)side;
#ifndef MINI_SHOGI_NO_MOVE_NUMBER
        --p->move_number;
#endif
        return 0;
    }

    if (drop.kind == PAWN) {
        int defender_check = position_in_check(p, 1 - side);
        if (defender_check < 0 ||
            (defender_check == 1 && !side_has_legal_board_reply(p))) {
            ++p->hand[side][drop.kind - PAWN];
            BOARD_SET(p, drop.to, EMPTY);
            p->side_to_move = (uint8_t)side;
#ifndef MINI_SHOGI_NO_MOVE_NUMBER
            --p->move_number;
#endif
            return 0;
        }
    }
#endif
    return 1;
#else
    next = *p;
    --next.hand[side][drop.kind - PAWN];
    BOARD_SET(&next, drop.to, MAKE_PIECE(side, drop.kind));
    next.side_to_move = (uint8_t)(1 - side);
#ifndef MINI_SHOGI_NO_MOVE_NUMBER
    ++next.move_number;
#endif

    if (position_in_check(&next, side) != 0)
        return 0;

    if (drop.kind == PAWN) {
        int defender_check = position_in_check(&next, 1 - side);
        if (defender_check < 0)
            return 0;
        if (defender_check == 1 && !side_has_legal_board_reply(&next))
            return 0;
    }

    *p = next;
    return 1;
#endif
}

int position_has_legal_move(const Position *p)
{
    Move moves[SHOGI_MAX_MOVES];
    Drop drops[SHOGI_MAX_MOVES];
    int side;
    int count;

    if (p == NULL || p->side_to_move > 1)
        return -1;
    side = p->side_to_move;
    if (position_in_check(p, side) < 0)
        return -1;

    count = generate_pseudo_legal(p, moves, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return -1;

    for (int i = 0; i < count; ++i) {
        Position next = *p;
        Move candidate = moves[i];

        candidate.promote = 0;
        if (position_apply_legal_move(&next, candidate))
            return 1;

        next = *p;
        candidate.promote = 1;
        if (position_apply_legal_move(&next, candidate))
            return 1;
    }

    count = generate_pseudo_legal_drops(p, drops, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return -1;

    for (int i = 0; i < count; ++i) {
        Position next = *p;
        if (position_apply_drop_if_king_safe(&next, drops[i]))
            return 1;
    }

    return 0;
}

int position_is_checkmate(const Position *p)
{
    int checked;
    int has_move;

    if (p == NULL || p->side_to_move > 1)
        return -1;

    checked = position_in_check(p, p->side_to_move);
    if (checked < 0)
        return -1;
    if (!checked)
        return 0;

    has_move = position_has_legal_move(p);
    if (has_move < 0)
        return -1;
    return has_move == 0;
}


#ifndef MINI_SHOGI_NO_MOVE_NUMBER
int position_entering_king_declaration(const Position *p)
{
    int side;
    int king_square = -1;
    int camp_pieces = 0;
    int points = 0;
    int checked;
    int other_checked;

    if (p == NULL || p->side_to_move > 1 || p->move_number == 0)
        return DECLARATION_INVALID;

    side = p->side_to_move;
    checked = position_in_check(p, side);
    other_checked = position_in_check(p, 1 - side);
    /* Both kings must exist exactly once; only the declaring king's check
       status is a declaration condition under the published rule. */
    if (checked < 0 || other_checked < 0)
        return DECLARATION_INVALID;

    if (p->move_number > 500 || checked != 0)
        return DECLARATION_LOSES;

    for (int square = 0; square < SHOGI_SQUARES; ++square) {
        uint8_t piece = BOARD_GET(p, square);
        int kind;

        if (piece == EMPTY)
            continue;
        kind = PIECE_KIND(piece);
        if (kind < PAWN || kind > DRAGON)
            return DECLARATION_INVALID;

        if (PIECE_SIDE(piece) != side)
            continue;
        if (kind == KING) {
            king_square = square;
            continue;
        }
        if (in_promotion_zone(side, square)) {
            ++camp_pieces;
            points += (kind == BISHOP || kind == ROOK ||
                       kind == HORSE || kind == DRAGON) ? 5 : 1;
        }
    }

    if (king_square < 0)
        return DECLARATION_INVALID;
    if (!in_promotion_zone(side, king_square) || camp_pieces < 10)
        return DECLARATION_LOSES;

    for (int kind = PAWN; kind <= ROOK; ++kind) {
        int value = (kind == BISHOP || kind == ROOK) ? 5 : 1;
        points += p->hand[side][kind - PAWN] * value;
    }

    if (points >= 31)
        return DECLARATION_WINS;
    if (points >= 24)
        return DECLARATION_REPLAY;
    return DECLARATION_LOSES;
}

int position_impasse_due(const Position *p)
{
    int black_check;
    int white_check;
    int black_king_square = -1;
    int white_king_square = -1;

    if (p == NULL || p->side_to_move > 1 || p->move_number == 0)
        return -1;

    /* A valid Shogi position has exactly one king for each side. */
    black_check = position_in_check(p, 0);
    white_check = position_in_check(p, 1);
    if (black_check < 0 || white_check < 0 || (black_check && white_check))
        return -1;

    if ((p->side_to_move == 0 && white_check) ||
        (p->side_to_move == 1 && black_check))
        return -1;

    for (int square = 0; square < SHOGI_SQUARES; ++square) {
        uint8_t piece = BOARD_GET(p, square);
        if (piece == EMPTY || PIECE_KIND(piece) != KING)
            continue;
        if (PIECE_SIDE(piece) == 0)
            black_king_square = square;
        else
            white_king_square = square;
    }

    /*
     * JSA Article 9 addresses the 500-move boundary in an entering-king
     * situation. At least one king must be in the opponent's three-rank camp.
     */
    if (black_king_square / 9 > 2 && white_king_square / 9 < 6)
        return 0;

    if (p->move_number <= 500)
        return 0;

    /* A check still active after move 500 postpones the boundary. */
    return p->side_to_move == 0
        ? (black_check ? 0 : 1)
        : (white_check ? 0 : 1);
}


#endif
