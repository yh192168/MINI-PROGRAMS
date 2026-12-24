#include "shogi.h"

#include <stddef.h>

#ifdef MINI_SHOGI_MAILBOX

/* 9 playable files + 2 side sentinels; 2 guard rows at each end cover
   every Shogi move, including the two-rank knight jump. */
#define MAILBOX_WIDTH 11
#define MAILBOX_ROWS 13
#define MAILBOX_SIZE (MAILBOX_WIDTH * MAILBOX_ROWS)
#define MAILBOX_OFFBOARD UINT8_MAX
#define MAILBOX_MIRROR_DELTA (2 * MAILBOX_WIDTH)

/* Only mailbox_add_for_side calls this helper; it has already
   checked the target sentinel and friendly-occupied case. */
static int mailbox_add(Move *out, int capacity, int count, int from,
                       int target
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
                       , int square
#endif
                       )
{
    if (count < capacity) {
        out[count].from = (uint8_t)from;
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
        out[count].to = (uint8_t)square;
#else
#ifdef MINI_SHOGI_MAILBOX_FAST_INDEX
        out[count].to = (uint8_t)(target - 2 * (target / MAILBOX_WIDTH) - 19);
#else
        int row = target / MAILBOX_WIDTH - 2;
        int file = target % MAILBOX_WIDTH - 1;
        out[count].to = (uint8_t)(row * 9 + file);
#endif
#endif
        out[count].promote = 0;
    }
    return count + 1;
}

static int mailbox_add_for_side(const uint8_t *board, Move *out, int capacity,
                                int count, int from, int target, int side
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
                                , int square
#endif
                                )
{
    uint8_t piece = board[target];

    if (piece == MAILBOX_OFFBOARD)
        return -1;
    if (piece != EMPTY && PIECE_SIDE(piece) == side)
        return -1;
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
    return mailbox_add(out, capacity, count, from, target, square);
#else
    return mailbox_add(out, capacity, count, from, target);
#endif
}

static int mailbox_step(const uint8_t *board, Move *out, int capacity,
                        int count, int from, int source,
                        const int8_t *directions, int direction_count, int side)
{
    for (int i = 0; i < direction_count; ++i) {
        int direction = directions[i];
#ifdef MINI_SHOGI_MAILBOX_SHARED_DIRS
        /* Flip row direction for White; preserve horizontal +/-1 steps. */
        if (side) {
            if (direction < -1)
                direction += MAILBOX_MIRROR_DELTA;
            else if (direction > 1)
                direction -= MAILBOX_MIRROR_DELTA;
        }
#endif
        int target = source + direction;
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
        int board_direction = direction;
        if (board_direction < -1)
            board_direction += 2;
        else if (board_direction > 1)
            board_direction -= 2;
        int next = mailbox_add_for_side(board, out, capacity, count,
                                        from, target, side,
                                        from + board_direction);
#else
        int next = mailbox_add_for_side(board, out, capacity, count,
                                        from, target, side);
#endif
        if (next >= 0)
            count = next;
    }
    return count;
}

static int mailbox_slide(const uint8_t *board, Move *out, int capacity,
                         int count, int from, int source,
                         const int8_t *directions, int direction_count, int side)
{
    for (int i = 0; i < direction_count; ++i) {
        int target = source + directions[i];
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
        int board_direction = directions[i];
        if (board_direction < -1)
            board_direction += 2;
        else if (board_direction > 1)
            board_direction -= 2;
        int square = from + board_direction;
#endif
#ifdef MINI_SHOGI_MAILBOX_SLIDE_INBOUNDS
        while (board[target] != MAILBOX_OFFBOARD) {
            uint8_t piece = board[target];
            if (piece != EMPTY && PIECE_SIDE(piece) == side)
                break;
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
            count = mailbox_add(out, capacity, count, from, target, square);
#else
            count = mailbox_add(out, capacity, count, from, target);
#endif
            if (piece != EMPTY)
                break;
            target += directions[i];
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
            square += board_direction;
#endif
        }
#else
        while (board[target] != MAILBOX_OFFBOARD) {
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
            int next = mailbox_add_for_side(board, out, capacity, count,
                                            from, target, side, square);
#else
            int next = mailbox_add_for_side(board, out, capacity, count,
                                            from, target, side);
#endif
            if (next < 0)
                break;
            count = next;
            if (board[target] != EMPTY)
                break;
            target += directions[i];
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
            square += board_direction;
#endif
        }
#endif
    }
    return count;
}

int generate_pseudo_legal(const Position *p, Move *out, int capacity)
{
#ifdef MINI_SHOGI_MAILBOX_SHARED_DIRS
    static const int8_t silver_dirs[5] = {-12, -11, -10, 10, 12};
    static const int8_t gold_dirs[6] = {-12, -11, -10, -1, 1, 11};
#else
    static const int8_t silver_black[5] = {-12, -11, -10, 10, 12};
    static const int8_t silver_white[5] = {10, 11, 12, -12, -10};
    static const int8_t gold_black[6] = {-12, -11, -10, -1, 1, 11};
    static const int8_t gold_white[6] = {10, 11, 12, -1, 1, -11};
#endif
    static const int8_t king_dirs[8] = {-12, -11, -10, -1, 1, 10, 11, 12};
    static const int8_t bishop_dirs[4] = {-12, -10, 10, 12};
    static const int8_t rook_dirs[4] = {-11, 11, -1, 1};
    uint8_t board[MAILBOX_SIZE];
    int count = 0;
    int forward;
    int side;
#ifdef MINI_SHOGI_MAILBOX_NESTED_INDEX
    int from = 0;
    int source = 23;
#endif

    if (p == NULL || p->side_to_move > 1)
        return -1;
    if (capacity < 0 || out == NULL)
        capacity = 0;

#ifdef MINI_SHOGI_MAILBOX_REP_STOS
    {
        uint8_t *destination = board;
        unsigned int remaining = MAILBOX_SIZE;
        __asm__ volatile ("rep stosb"
                          : "+D"(destination), "+c"(remaining)
                          : "a"(MAILBOX_OFFBOARD)
                          : "memory");
    }
#else
    for (int i = 0; i < MAILBOX_SIZE; ++i)
        board[i] = MAILBOX_OFFBOARD;
#endif
#if defined(MINI_SHOGI_MAILBOX_REP_MOVSB_COPY) && !defined(MINI_SHOGI_PACKED_BOARD)
    {
        const uint8_t *source = p->board;
        uint8_t *destination = board + 2 * MAILBOX_WIDTH + 1;
        unsigned int rows = 9;
        __asm__ volatile (
            "1:\\n\\t"
            "movl $9, %%ecx\\n\\t"
            "rep movsb\\n\\t"
            "addl $2, %1\\n\\t"
            "decl %k0\\n\\t"
            "jnz 1b"
            : "+a"(rows), "+D"(destination), "+S"(source)
            :
            : "ecx", "memory", "cc");
    }
#else
    for (int row = 0; row < 9; ++row)
        for (int file = 0; file < 9; ++file)
            board[(row + 2) * MAILBOX_WIDTH + file + 1] =
                BOARD_GET(p, row * 9 + file);
#endif

    side = p->side_to_move;
    forward = side ? MAILBOX_WIDTH : -MAILBOX_WIDTH;

#ifdef MINI_SHOGI_MAILBOX_NESTED_INDEX
    for (int row = 0; row < 9; ++row) {
        for (int file = 0; file < 9; ++file, ++from, ++source) {
#else
    for (int from = 0; from < 81; ++from) {
#endif
        uint8_t piece = BOARD_GET(p, from);
        int kind;
#ifndef MINI_SHOGI_MAILBOX_NESTED_INDEX
        int source;
#endif
        int next;

        if (piece == EMPTY || PIECE_SIDE(piece) != side)
            continue;
        kind = PIECE_KIND(piece);
#ifndef MINI_SHOGI_MAILBOX_NESTED_INDEX
#ifdef MINI_SHOGI_MAILBOX_FAST_INDEX
        source = from + 2 * (from / 9) + 23;
#else
        source = (from / 9 + 2) * MAILBOX_WIDTH + (from % 9 + 1);
#endif
#endif

        switch (kind) {
        case PAWN:
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
            next = mailbox_add_for_side(board, out, capacity, count,
                                        from, source + forward, side,
                                        from + (side ? 9 : -9));
#else
            next = mailbox_add_for_side(board, out, capacity, count,
                                        from, source + forward, side);
#endif
            if (next >= 0) count = next;
            break;
        case LANCE: {
#ifdef MINI_SHOGI_LANCE_GENERIC_SLIDE
            int8_t lance_direction = (int8_t)forward;
            count = mailbox_slide(board, out, capacity, count, from, source,
                                  &lance_direction, 1, side);
#else
            int target = source + forward;
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
            int square = from + (side ? 9 : -9);
            int board_forward = side ? 9 : -9;
#endif
            while (board[target] != MAILBOX_OFFBOARD) {
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
                next = mailbox_add_for_side(board, out, capacity, count,
                                             from, target, side, square);
#else
                next = mailbox_add_for_side(board, out, capacity, count,
                                             from, target, side);
#endif
                if (next < 0) break;
                count = next;
                if (board[target] != EMPTY) break;
                target += forward;
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
                square += board_forward;
#endif
            }
#endif
            break;
        }
        case KNIGHT: {
            int target = source + 2 * forward;
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
            int target_square = from + 2 * (side ? 9 : -9);
            next = mailbox_add_for_side(board, out, capacity, count,
                                        from, target - 1, side,
                                        target_square - 1);
#else
            next = mailbox_add_for_side(board, out, capacity, count,
                                        from, target - 1, side);
#endif
            if (next >= 0) count = next;
#ifdef MINI_SHOGI_MAILBOX_TRACK_DEST
            next = mailbox_add_for_side(board, out, capacity, count,
                                        from, target + 1, side,
                                        target_square + 1);
#else
            next = mailbox_add_for_side(board, out, capacity, count,
                                        from, target + 1, side);
#endif
            if (next >= 0) count = next;
            break;
        }
        case SILVER:
#ifdef MINI_SHOGI_MAILBOX_SHARED_DIRS
            count = mailbox_step(board, out, capacity, count, from, source,
                                 silver_dirs, 5, side);
#else
            count = mailbox_step(board, out, capacity, count, from, source,
                                 side ? silver_white : silver_black, 5, side);
#endif
            break;
        case GOLD:
        case PRO_PAWN:
        case PRO_LANCE:
        case PRO_KNIGHT:
        case PRO_SILVER:
#ifdef MINI_SHOGI_MAILBOX_SHARED_DIRS
            count = mailbox_step(board, out, capacity, count, from, source,
                                 gold_dirs, 6, side);
#else
            count = mailbox_step(board, out, capacity, count, from, source,
                                 side ? gold_white : gold_black, 6, side);
#endif
            break;
        case BISHOP:
            count = mailbox_slide(board, out, capacity, count, from, source,
                                  bishop_dirs, 4, side);
            break;
        case ROOK:
            count = mailbox_slide(board, out, capacity, count, from, source,
                                  rook_dirs, 4, side);
            break;
        case KING:
            count = mailbox_step(board, out, capacity, count, from, source,
                                 king_dirs, 8, side);
            break;
        case HORSE:
            count = mailbox_slide(board, out, capacity, count, from, source,
                                  bishop_dirs, 4, side);
            count = mailbox_step(board, out, capacity, count, from, source,
                                 rook_dirs, 4, side);
            break;
        case DRAGON:
            count = mailbox_slide(board, out, capacity, count, from, source,
                                  rook_dirs, 4, side);
            count = mailbox_step(board, out, capacity, count, from, source,
                                 bishop_dirs, 4, side);
            break;
        default:
            break;
        }
#ifdef MINI_SHOGI_MAILBOX_NESTED_INDEX
        }
        source += 2;
    }
#else
    }
#endif
    return count;
}

#else

static int inside(int rank, int file)
{
    return rank >= 0 && rank < 9 && file >= 0 && file < 9;
}

static int add_move(const Position *p, Move *out, int capacity,
                    int count, int from, int rank, int file)
{
    int to = rank * 9 + file;
    uint8_t target = BOARD_GET(p, to);

    if (target != EMPTY && PIECE_SIDE(target) == p->side_to_move)
        return -1;

    if (count < capacity) {
        out[count].from = (uint8_t)from;
        out[count].to = (uint8_t)to;
        out[count].promote = 0;
    }
    return count + 1;
}

static int step_moves(const Position *p, Move *out, int capacity, int count,
                      int from, int rank, int file,
                      const int8_t *directions, int direction_count,
                      int forward)
{
#ifdef MINI_SHOGI_RELATIVE_DIRECTIONS
    /* Direction tables are stored in Black's orientation. */
    const int row_direction = -forward;
#else
    const int row_direction = 1;
    (void)forward;
#endif
    for (int i = 0; i < direction_count; ++i) {
        int r = rank + directions[2 * i] * row_direction;
        int f = file + directions[2 * i + 1];
        if (!inside(r, f))
            continue;
        int next = add_move(p, out, capacity, count, from, r, f);
        if (next >= 0)
            count = next;
    }
    return count;
}

static int slide_moves(const Position *p, Move *out, int capacity, int count,
                       int from, int rank, int file,
                       const int8_t *directions, int direction_count,
                       int forward)
{
#ifdef MINI_SHOGI_RELATIVE_DIRECTIONS
    /* Direction tables are stored in Black's orientation. */
    const int row_direction = -forward;
#else
    const int row_direction = 1;
    (void)forward;
#endif
    for (int i = 0; i < direction_count; ++i) {
        int r = rank + directions[2 * i] * row_direction;
        int f = file + directions[2 * i + 1];
        while (inside(r, f)) {
            int next = add_move(p, out, capacity, count, from, r, f);
            if (next < 0)
                break;
            count = next;
            if (BOARD_GET(p, r * 9 + f) != EMPTY)
                break;
            r += directions[2 * i] * row_direction;
            f += directions[2 * i + 1];
        }
    }
    return count;
}

int generate_pseudo_legal(const Position *p, Move *out, int capacity)
{
    static const int8_t gold_black[6][2] = {
        {-1,-1}, {-1,0}, {-1,1}, {0,-1}, {0,1}, {1,0}
    };
#ifndef MINI_SHOGI_RELATIVE_DIRECTIONS
    static const int8_t gold_white[6][2] = {
        {1,-1}, {1,0}, {1,1}, {0,-1}, {0,1}, {-1,0}
    };
#endif
    static const int8_t silver_black[5][2] = {
        {-1,-1}, {-1,0}, {-1,1}, {1,-1}, {1,1}
    };
#ifndef MINI_SHOGI_RELATIVE_DIRECTIONS
    static const int8_t silver_white[5][2] = {
        {1,-1}, {1,0}, {1,1}, {-1,-1}, {-1,1}
    };
#endif
    static const int8_t king_dirs[8][2] = {
        {-1,-1}, {-1,0}, {-1,1}, {0,-1},
        {0,1}, {1,-1}, {1,0}, {1,1}
    };
    static const int8_t bishop_dirs[4][2] = {
        {-1,-1}, {-1,1}, {1,-1}, {1,1}
    };
    static const int8_t rook_dirs[4][2] = {
        {-1,0}, {1,0}, {0,-1}, {0,1}
    };
    int count = 0;
    int forward;

    if (p == NULL || p->side_to_move > 1)
        return -1;
    if (capacity < 0 || out == NULL)
        capacity = 0;

    forward = p->side_to_move ? 1 : -1;

    for (int from = 0; from < SHOGI_SQUARES; ++from) {
        uint8_t piece = BOARD_GET(p, from);
        int kind, rank, file, next;
        if (piece == EMPTY || PIECE_SIDE(piece) != p->side_to_move)
            continue;

        kind = PIECE_KIND(piece);
        rank = from / 9;
        file = from % 9;

        switch (kind) {
        case PAWN:
            if (inside(rank + forward, file)) {
                next = add_move(p, out, capacity, count, from,
                                rank + forward, file);
                if (next >= 0) count = next;
            }
            break;

        case LANCE: {
            int r = rank + forward;
            while (inside(r, file)) {
                next = add_move(p, out, capacity, count, from, r, file);
                if (next < 0) break;
                count = next;
                if (BOARD_GET(p, r * 9 + file) != EMPTY) break;
                r += forward;
            }
            break;
        }

        case KNIGHT:
            for (int df = -1; df <= 1; df += 2) {
                int r = rank + 2 * forward, f = file + df;
                if (inside(r, f)) {
                    next = add_move(p, out, capacity, count, from, r, f);
                    if (next >= 0) count = next;
                }
            }
            break;

        case SILVER:
#ifdef MINI_SHOGI_RELATIVE_DIRECTIONS
            count = step_moves(p, out, capacity, count, from, rank, file,
                               &silver_black[0][0], 5, forward);
#else
            count = step_moves(p, out, capacity, count, from, rank, file,
                               p->side_to_move ? &silver_white[0][0]
                                               : &silver_black[0][0], 5, forward);
#endif
            break;

        case GOLD:
        case PRO_PAWN:
        case PRO_LANCE:
        case PRO_KNIGHT:
        case PRO_SILVER:
#ifdef MINI_SHOGI_RELATIVE_DIRECTIONS
            count = step_moves(p, out, capacity, count, from, rank, file,
                               &gold_black[0][0], 6, forward);
#else
            count = step_moves(p, out, capacity, count, from, rank, file,
                               p->side_to_move ? &gold_white[0][0]
                                               : &gold_black[0][0], 6, forward);
#endif
            break;

        case BISHOP:
            count = slide_moves(p, out, capacity, count, from,
                                rank, file, &bishop_dirs[0][0], 4, forward);
            break;

        case ROOK:
            count = slide_moves(p, out, capacity, count, from,
                                rank, file, &rook_dirs[0][0], 4, forward);
            break;

        case KING:
            count = step_moves(p, out, capacity, count, from,
                               rank, file, &king_dirs[0][0], 8, forward);
            break;

        case HORSE:
            count = slide_moves(p, out, capacity, count, from,
                                rank, file, &bishop_dirs[0][0], 4, forward);
            count = step_moves(p, out, capacity, count, from,
                               rank, file, &rook_dirs[0][0], 4, forward);
            break;

        case DRAGON:
            count = slide_moves(p, out, capacity, count, from,
                                rank, file, &rook_dirs[0][0], 4, forward);
            count = step_moves(p, out, capacity, count, from,
                               rank, file, &bishop_dirs[0][0], 4, forward);
            break;

        default:
            break;
        }
    }
    return count;
}

#endif /* MINI_SHOGI_MAILBOX */
