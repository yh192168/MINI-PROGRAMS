#include "shogi.h"

#include <stddef.h>

#ifdef MINI_SHOGI_MAILBOX

/* Ten-column mailbox: nine playable files and one side sentinel. A leading
   guard byte protects the first knight's leftward probe in the top guard row. */
#ifdef MINI_SHOGI_MAILBOX10
#define MAILBOX_WIDTH 10
#define MAILBOX_BIAS 1
#define MAILBOX_SIZE (MAILBOX_WIDTH * 13 + MAILBOX_BIAS)
#else
#define MAILBOX_WIDTH 11
#define MAILBOX_BIAS 1
#define MAILBOX_SIZE (MAILBOX_WIDTH * 13)
#endif
#define MAILBOX_OFFBOARD UINT8_MAX
#define MAILBOX_MIRROR_DELTA (2 * MAILBOX_WIDTH)

static int mailbox_add(const uint8_t *board, Move *out, int capacity,
                       int count, int from, int target, int side)
{
    uint8_t piece = board[target];
    if (piece == MAILBOX_OFFBOARD ||
        (piece != EMPTY && PIECE_SIDE(piece) == side))
        return -1;
    if (count < capacity) {
        out[count].from = (uint8_t)from;
#ifdef MINI_SHOGI_MAILBOX10
        out[count].to = (uint8_t)(target - target / MAILBOX_WIDTH - 18 - MAILBOX_BIAS);
#else
        out[count].to = (uint8_t)(target - 2 * (target / MAILBOX_WIDTH) - 19);
#endif
        out[count].promote = 0;
    }
    return count + 1;
}

#if !defined(MINI_SHOGI_MAILBOX_TABLE) && !defined(MINI_SHOGI_MAILBOX_TABLE_ALL) && !defined(MINI_SHOGI_MAILBOX_TABLE_SIGNED)
static int mailbox_step(const uint8_t *board, Move *out, int capacity,
                        int count, int from, int source,
                        const int8_t *directions, int direction_count, int side)
{
    for (int i = 0; i < direction_count; ++i) {
        int direction = directions[i];
#ifdef MINI_SHOGI_MAILBOX_SHARED_DIRS
#ifdef MINI_SHOGI_MAILBOX_NEGATE_DIRS
        /* Every step/ray set is horizontally symmetric. */
        if (side) direction = -direction;
#else
        /* Flip row direction for White; preserve horizontal +/-1 steps. */
        if (side) {
            if (direction < -1)
                direction += MAILBOX_MIRROR_DELTA;
            else if (direction > 1)
                direction -= MAILBOX_MIRROR_DELTA;
        }
#endif
#endif
        int target = source + direction;
        int next = mailbox_add(board, out, capacity, count,
                                        from, target, side);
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
        while (board[target] != MAILBOX_OFFBOARD) {
            int next = mailbox_add(board, out, capacity, count,
                                            from, target, side);
            if (next < 0)
                break;
            count = next;
            if (board[target] != EMPTY)
                break;
            target += directions[i];
        }
    }
    return count;
}

#endif
#ifdef MINI_SHOGI_MAILBOX_TABLE_SIGNED
#ifdef MINI_SHOGI_MAILBOX10
static const uint8_t mailbox_direction_table_signed[] = {
    0x76,0,
    0xf6,0,
    0x6b,0x6d,0,
    0x75,0x76,0x77,0x09,0x0b,0,
    0x75,0x76,0x77,0x7f,0x01,0x0a,0,
    0xf5,0xf7,0x89,0x8b,0,
    0xf6,0x8a,0xff,0x81,0,
    0x75,0x76,0x77,0x7f,0x01,0x09,0x0a,0x0b,0,
    0xf5,0xf7,0x89,0x8b,0x76,0x0a,0xff,0x81,0,
    0xf6,0x8a,0xff,0x81,0x75,0x77,0x09,0x0b,0
};
#else
static const uint8_t mailbox_direction_table_signed[] = {
    0x75,0,
    0xf5,0,
    0x69,0x6b,0,
    0x74,0x75,0x76,0x0a,0x0c,0,
    0x74,0x75,0x76,0x7f,0x01,0x0b,0,
    0xf4,0xf6,0x8a,0x8c,0,
    0xf5,0x8b,0xff,0x81,0,
    0x74,0x75,0x76,0x7f,0x01,0x0a,0x0b,0x0c,0,
    0xf4,0xf6,0x8a,0x8c,0x75,0x0b,0xff,0x81,0,
    0xf5,0x8b,0xff,0x81,0x74,0x76,0x0a,0x0c,0
};
#endif
static const uint8_t mailbox_piece_offsets_signed[15] = {
    0, 0, 2, 4, 7, 13, 20, 25, 30, 13, 13, 13, 13, 39, 48
};
#endif

#ifdef MINI_SHOGI_MAILBOX_TABLE_ALL
#ifdef MINI_SHOGI_MAILBOX10
static const uint8_t mailbox_direction_table_all[] = {
    0x40,0,
    0xc0,0,
    0x41,0x42,0,
    0x35,0x36,0x37,0x09,0x0b,0,
    0x35,0x36,0x37,0x3f,0x01,0x0a,0,
    0xb5,0xb7,0x89,0x8b,0,
    0xb6,0x8a,0xbf,0x81,0,
    0x35,0x36,0x37,0x3f,0x01,0x09,0x0a,0x0b,0,
    0xb5,0xb7,0x89,0x8b,0x36,0x0a,0x3f,0x01,0,
    0xb6,0x8a,0xbf,0x81,0x35,0x37,0x09,0x0b,0
};
#else
static const uint8_t mailbox_direction_table_all[] = {
    0x40,0,
    0xc0,0,
    0x41,0x42,0,
    0x34,0x35,0x36,0x0a,0x0c,0,
    0x34,0x35,0x36,0x3f,0x01,0x0b,0,
    0xb4,0xb6,0x8a,0x8c,0,
    0xb5,0x8b,0xbf,0x81,0,
    0x34,0x35,0x36,0x3f,0x01,0x0a,0x0b,0x0c,0,
    0xb4,0xb6,0x8a,0x8c,0x35,0x0b,0x3f,0x01,0,
    0xb5,0x8b,0xbf,0x81,0x34,0x36,0x0a,0x0c,0
};
#endif
static const uint8_t mailbox_piece_offsets_all[15] = {
    0, 0, 2, 4, 7, 13, 20, 25, 30, 13, 13, 13, 13, 39, 48
};
#endif

#ifdef MINI_SHOGI_MAILBOX_TABLE
#ifdef MINI_SHOGI_MAILBOX10
static const uint8_t mailbox_direction_table[] = {
    0x75,0x76,0x77,0x09,0x0b,0,
    0x75,0x76,0x77,0x7f,0x01,0x0a,0,
    0xf5,0xf7,0x89,0x8b,0,
    0xf6,0x8a,0xff,0x81,0,
    0x75,0x76,0x77,0x7f,0x01,0x09,0x0a,0x0b,0,
    0xf5,0xf7,0x89,0x8b,0x76,0x0a,0x7f,0x01,0,
    0xf6,0x8a,0xff,0x81,0x75,0x77,0x09,0x0b,0
};
#else
static const uint8_t mailbox_direction_table[] = {
    0x74,0x75,0x76,0x0a,0x0c,0,
    0x74,0x75,0x76,0x7f,0x01,0x0b,0,
    0xf4,0xf6,0x8a,0x8c,0,
    0xf5,0x8b,0xff,0x81,0,
    0x74,0x75,0x76,0x7f,0x01,0x0a,0x0b,0x0c,0,
    0xf4,0xf6,0x8a,0x8c,0x75,0x0b,0x7f,0x01,0,
    0xf5,0x8b,0xff,0x81,0x74,0x76,0x0a,0x0c,0
};
#endif
static const uint8_t mailbox_piece_offsets[15] = {
    0, 0, 0, 0, 0, 6, 13, 18, 23, 6, 6, 6, 6, 32, 41
};
#endif

int generate_pseudo_legal(const Position *p, Move *out, int capacity)
{
#if !defined(MINI_SHOGI_MAILBOX_TABLE) && !defined(MINI_SHOGI_MAILBOX_TABLE_ALL) && !defined(MINI_SHOGI_MAILBOX_TABLE_SIGNED)
#ifdef MINI_SHOGI_MAILBOX10
#ifdef MINI_SHOGI_MAILBOX_SHARED_DIRS
    static const int8_t silver_dirs[5] = {-11, -10, -9, 9, 11};
    static const int8_t gold_dirs[6] = {-11, -10, -9, -1, 1, 10};
#else
    static const int8_t silver_black[5] = {-11, -10, -9, 9, 11};
    static const int8_t silver_white[5] = {9, 10, 11, -11, -9};
    static const int8_t gold_black[6] = {-11, -10, -9, -1, 1, 10};
    static const int8_t gold_white[6] = {9, 10, 11, -1, 1, -10};
#endif
    static const int8_t king_dirs[8] = {-11, -10, -9, -1, 1, 9, 10, 11};
    static const int8_t bishop_dirs[4] = {-11, -9, 9, 11};
    static const int8_t rook_dirs[4] = {-10, 10, -1, 1};
#else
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
#endif
#endif
    uint8_t board[MAILBOX_SIZE];
    int count = 0;
    int forward;
    int side;

    if (p == NULL || p->side_to_move > 1)
        return -1;
    if (capacity < 0 || out == NULL)
        capacity = 0;

#ifdef MINI_SHOGI_MAILBOX_BULK_INIT
    __builtin_memset(board, MAILBOX_OFFBOARD, sizeof(board));
    for (int row = 0; row < 9; ++row)
        __builtin_memcpy(board + (row + 2) * MAILBOX_WIDTH + MAILBOX_BIAS,
                         p->board + row * 9, 9);
#else
    for (int i = 0; i < MAILBOX_SIZE; ++i)
        board[i] = MAILBOX_OFFBOARD;
    for (int row = 0; row < 9; ++row)
        for (int file = 0; file < 9; ++file)
            board[(row + 2) * MAILBOX_WIDTH + file + MAILBOX_BIAS] =
                p->board[row * 9 + file];
#endif

    side = p->side_to_move;
    forward = side ? MAILBOX_WIDTH : -MAILBOX_WIDTH;

    for (int from = 0; from < 81; ++from) {
        uint8_t piece = p->board[from];
        int kind;
        int source;
        int next;

        if (piece == EMPTY || PIECE_SIDE(piece) != side)
            continue;
        kind = PIECE_KIND(piece);
#ifdef MINI_SHOGI_MAILBOX10
        source = from + from / 9 + 20 + MAILBOX_BIAS;
#else
        source = (from / 9 + 2) * MAILBOX_WIDTH + (from % 9 + 1);
#endif

#ifdef MINI_SHOGI_MAILBOX_TABLE_SIGNED
        if (kind < PAWN || kind > DRAGON)
            continue;
        {
            const uint8_t *directions =
                mailbox_direction_table_signed + mailbox_piece_offsets_signed[kind];
            for (;;) {
                unsigned encoded = *directions++;
                int direction, target, next;
                int sliding;
                if (!encoded) break;
                direction = (int)(encoded & 0x7f);
                if (direction & 0x40) direction -= 0x80;
                sliding = encoded & 0x80;
                if (side) {
#ifdef MINI_SHOGI_MAILBOX_NEGATE_DIRS
                    direction = -direction;
#else
                    if (direction < -1)
                        direction += MAILBOX_MIRROR_DELTA;
                    else if (direction > 1)
                        direction -= MAILBOX_MIRROR_DELTA;
#endif
                }
                target = source + direction;
                for (;;) {
                    next = mailbox_add(board, out, capacity, count,
                                       from, target, side);
                    if (next < 0) break;
                    count = next;
                    if (!sliding || board[target] != EMPTY) break;
                    target += direction;
                }
            }
        }
#elif defined(MINI_SHOGI_MAILBOX_TABLE_ALL)
        if (kind < PAWN || kind > DRAGON)
            continue;
        {
            const uint8_t *directions =
                mailbox_direction_table_all + mailbox_piece_offsets_all[kind];
            for (;;) {
                unsigned encoded = *directions++;
                int direction;
                int sliding;
                int target;
                if (!encoded) break;
                sliding = encoded & 0x80;
                if (encoded & 0x40) {
                    switch (encoded & 0x3f) {
                    case 0: direction = forward; break;
                    case 1: direction = 2 * forward - 1; break;
                    default: direction = 2 * forward + 1; break;
                    }
                } else {
                    direction = (int)(encoded & 0x3f);
                    if (direction & 0x20) direction -= 0x40;
                    if (side) {
#ifdef MINI_SHOGI_MAILBOX_NEGATE_DIRS
                        direction = -direction;
#else
                        if (direction < -1)
                            direction += MAILBOX_MIRROR_DELTA;
                        else if (direction > 1)
                            direction -= MAILBOX_MIRROR_DELTA;
#endif
                    }
                }
                target = source + direction;
                for (;;) {
                    next = mailbox_add(board, out, capacity, count,
                                                from, target, side);
                    if (next < 0) break;
                    count = next;
                    if (!sliding || board[target] != EMPTY) break;
                    target += direction;
                }
            }
        }
#elif defined(MINI_SHOGI_MAILBOX_TABLE)
        if (kind == PAWN) {
            next = mailbox_add(board, out, capacity, count,
                                        from, source + forward, side);
            if (next >= 0) count = next;
        } else if (kind == LANCE) {
            int target = source + forward;
            while (board[target] != MAILBOX_OFFBOARD) {
                next = mailbox_add(board, out, capacity, count,
                                            from, target, side);
                if (next < 0) break;
                count = next;
                if (board[target] != EMPTY) break;
                target += forward;
            }
        } else if (kind == KNIGHT) {
            int target = source + 2 * forward;
            next = mailbox_add(board, out, capacity, count,
                                        from, target - 1, side);
            if (next >= 0) count = next;
            next = mailbox_add(board, out, capacity, count,
                                        from, target + 1, side);
            if (next >= 0) count = next;
        } else if (kind >= SILVER && kind <= DRAGON) {
            const uint8_t *directions =
                mailbox_direction_table + mailbox_piece_offsets[kind];
            for (;;) {
                unsigned encoded = *directions++;
                int direction;
                int sliding;
                int target;
                if (!encoded) break;
                direction = (int)(encoded & 0x7f);
                if (direction & 0x40) direction -= 0x80;
                sliding = encoded & 0x80;
                if (side) {
#ifdef MINI_SHOGI_MAILBOX_NEGATE_DIRS
                    direction = -direction;
#else
                    if (direction < -1)
                        direction += MAILBOX_MIRROR_DELTA;
                    else if (direction > 1)
                        direction -= MAILBOX_MIRROR_DELTA;
#endif
                }
                target = source + direction;
                for (;;) {
                    next = mailbox_add(board, out, capacity, count,
                                                from, target, side);
                    if (next < 0) break;
                    count = next;
                    if (!sliding || board[target] != EMPTY) break;
                    target += direction;
                }
            }
        }
#else
        switch (kind) {
        case PAWN:
            next = mailbox_add(board, out, capacity, count,
                                        from, source + forward, side);
            if (next >= 0) count = next;
            break;
        case LANCE: {
            int target = source + forward;
            while (board[target] != MAILBOX_OFFBOARD) {
                next = mailbox_add(board, out, capacity, count,
                                             from, target, side);
                if (next < 0) break;
                count = next;
                if (board[target] != EMPTY) break;
                target += forward;
            }
            break;
        }
        case KNIGHT: {
            int target = source + 2 * forward;
            next = mailbox_add(board, out, capacity, count,
                                        from, target - 1, side);
            if (next >= 0) count = next;
            next = mailbox_add(board, out, capacity, count,
                                        from, target + 1, side);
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
#endif
    }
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
    uint8_t target = p->board[to];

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
            if (p->board[r * 9 + f] != EMPTY)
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
        uint8_t piece = p->board[from];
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
                if (p->board[r * 9 + file] != EMPTY) break;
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
