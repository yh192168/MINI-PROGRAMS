#include "shogi.h"

#include <stddef.h>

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
                      const int8_t *directions, int direction_count)
{
    for (int i = 0; i < direction_count; ++i) {
        int r = rank + directions[2 * i];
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
                       const int8_t *directions, int direction_count)
{
    for (int i = 0; i < direction_count; ++i) {
        int r = rank + directions[2 * i];
        int f = file + directions[2 * i + 1];
        while (inside(r, f)) {
            int next = add_move(p, out, capacity, count, from, r, f);
            if (next < 0)
                break;
            count = next;
            if (p->board[r * 9 + f] != EMPTY)
                break;
            r += directions[2 * i];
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
    static const int8_t silver_black[5][2] = {
        {-1,-1}, {-1,0}, {-1,1}, {1,-1}, {1,1}
    };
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
    int black_relative;

    if (p == NULL || p->side_to_move > 1)
        return -1;
    if (capacity < 0 || out == NULL)
        capacity = 0;

    forward = p->side_to_move ? 1 : -1;
    black_relative = p->side_to_move ? -1 : 1;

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

        case SILVER: {
            int8_t dirs[5][2];
            for (int i = 0; i < 5; ++i) {
                dirs[i][0] = silver_black[i][0] * black_relative;
                dirs[i][1] = silver_black[i][1];
            }
            count = step_moves(p, out, capacity, count, from,
                               rank, file, &dirs[0][0], 5);
            break;
        }

        case GOLD:
        case PRO_PAWN:
        case PRO_LANCE:
        case PRO_KNIGHT:
        case PRO_SILVER: {
            int8_t dirs[6][2];
            for (int i = 0; i < 6; ++i) {
                dirs[i][0] = gold_black[i][0] * black_relative;
                dirs[i][1] = gold_black[i][1];
            }
            count = step_moves(p, out, capacity, count, from,
                               rank, file, &dirs[0][0], 6);
            break;
        }

        case BISHOP:
            count = slide_moves(p, out, capacity, count, from,
                                rank, file, &bishop_dirs[0][0], 4);
            break;

        case ROOK:
            count = slide_moves(p, out, capacity, count, from,
                                rank, file, &rook_dirs[0][0], 4);
            break;

        case KING:
            count = step_moves(p, out, capacity, count, from,
                               rank, file, &king_dirs[0][0], 8);
            break;

        case HORSE:
            count = slide_moves(p, out, capacity, count, from,
                                rank, file, &bishop_dirs[0][0], 4);
            count = step_moves(p, out, capacity, count, from,
                               rank, file, &rook_dirs[0][0], 4);
            break;

        case DRAGON:
            count = slide_moves(p, out, capacity, count, from,
                                rank, file, &rook_dirs[0][0], 4);
            count = step_moves(p, out, capacity, count, from,
                               rank, file, &bishop_dirs[0][0], 4);
            break;

        default:
            break;
        }
    }
    return count;
}
