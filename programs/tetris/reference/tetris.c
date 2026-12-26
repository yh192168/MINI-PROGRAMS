#include "tetris.h"

#include <string.h>

static const uint8_t base_shape[TETRIS_PIECES][4] = {
    { 0x0F, 0x00, 0x00, 0x00 }, /* I */
    { 0x06, 0x06, 0x00, 0x00 }, /* O */
    { 0x07, 0x02, 0x00, 0x00 }, /* T */
    { 0x06, 0x03, 0x00, 0x00 }, /* S */
    { 0x03, 0x06, 0x00, 0x00 }, /* Z */
    { 0x07, 0x01, 0x00, 0x00 }, /* J */
    { 0x07, 0x04, 0x00, 0x00 }  /* L */
};

static uint32_t next_random(Tetris *game) {
    uint32_t x = game->rng;
    if (!x) x = 0x9E3779B9u;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    game->rng = x;
    return x;
}

static int occupied(int piece, int rotation, int x, int y) {
    int by, bx;
    rotation &= 3;
    if (piece < 0 || piece >= TETRIS_PIECES) return 0;
    for (by = 0; by < 4; ++by) {
        for (bx = 0; bx < 4; ++bx) {
            int tx, ty;
            if (!(base_shape[piece][by] & (1u << bx))) continue;
            switch (rotation) {
                case 0: tx = bx;     ty = by;     break;
                case 1: tx = 3 - by; ty = bx;     break;
                case 2: tx = 3 - bx; ty = 3 - by; break;
                default: tx = by;    ty = 3 - bx; break;
            }
            if (tx == x && ty == y) return 1;
        }
    }
    return 0;
}

int tetris_can_place(const Tetris *game, int piece, int rotation, int x, int y) {
    int px, py;
    if (!game || piece < 0 || piece >= TETRIS_PIECES) return 0;
    for (py = 0; py < 4; ++py) {
        for (px = 0; px < 4; ++px) {
            int gx, gy;
            if (!occupied(piece, rotation, px, py)) continue;
            gx = x + px;
            gy = y + py;
            if (gx < 0 || gx >= TETRIS_WIDTH || gy >= TETRIS_HEIGHT) return 0;
            if (gy >= 0 && game->board[gy][gx]) return 0;
        }
    }
    return 1;
}

static void spawn_piece(Tetris *game) {
    game->piece = (uint8_t)(next_random(game) % TETRIS_PIECES);
    game->rotation = 0;
    game->x = 3;
    game->y = 0;
    if (!tetris_can_place(game, game->piece, game->rotation, game->x, game->y))
        game->game_over = 1;
}

void tetris_init(Tetris *game, uint32_t seed) {
    if (!game) return;
    memset(game, 0, sizeof *game);
    game->rng = seed ? seed : 1u;
    spawn_piece(game);
}

int tetris_move(Tetris *game, int dx, int dy) {
    if (!game || game->game_over) return 0;
    if (!tetris_can_place(game, game->piece, game->rotation,
                          game->x + dx, game->y + dy)) return 0;
    game->x = (int8_t)(game->x + dx);
    game->y = (int8_t)(game->y + dy);
    return 1;
}

int tetris_rotate(Tetris *game) {
    int next;
    if (!game || game->game_over) return 0;
    if (game->piece == 1) return 1; /* O is rotation-invariant. */
    next = (game->rotation + 1) & 3;
    if (!tetris_can_place(game, game->piece, next, game->x, game->y)) return 0;
    game->rotation = (uint8_t)next;
    return 1;
}

int tetris_clear_lines(Tetris *game) {
    int read_y, write_y = TETRIS_HEIGHT - 1, cleared = 0;
    static const uint16_t points[] = { 0, 100, 300, 500, 800 };

    if (!game) return 0;
    for (read_y = TETRIS_HEIGHT - 1; read_y >= 0; --read_y) {
        int x, full = 1;
        for (x = 0; x < TETRIS_WIDTH; ++x) {
            if (!game->board[read_y][x]) { full = 0; break; }
        }
        if (full) {
            ++cleared;
            continue;
        }
        if (write_y != read_y)
            memcpy(game->board[write_y], game->board[read_y], TETRIS_WIDTH);
        --write_y;
    }
    while (write_y >= 0) {
        memset(game->board[write_y], 0, TETRIS_WIDTH);
        --write_y;
    }
    game->lines += (uint32_t)cleared;
    game->score += points[cleared > 4 ? 4 : cleared];
    return cleared;
}

void tetris_lock_piece(Tetris *game) {
    int px, py;
    if (!game || game->game_over) return;
    for (py = 0; py < 4; ++py) {
        for (px = 0; px < 4; ++px) {
            int gx, gy;
            if (!occupied(game->piece, game->rotation, px, py)) continue;
            gx = game->x + px;
            gy = game->y + py;
            if (gy < 0) {
                game->game_over = 1;
                return;
            }
            if (gx >= 0 && gx < TETRIS_WIDTH && gy < TETRIS_HEIGHT)
                game->board[gy][gx] = 1;
        }
    }
    tetris_clear_lines(game);
    spawn_piece(game);
}

int tetris_tick(Tetris *game) {
    if (!game || game->game_over) return 0;
    if (tetris_can_place(game, game->piece, game->rotation, game->x, game->y + 1)) {
        ++game->y;
        return 1;
    }
    tetris_lock_piece(game);
    return !game->game_over;
}

int tetris_hard_drop(Tetris *game) {
    if (!game || game->game_over) return 0;
    while (tetris_can_place(game, game->piece, game->rotation, game->x, game->y + 1))
        ++game->y;
    tetris_lock_piece(game);
    return !game->game_over;
}
