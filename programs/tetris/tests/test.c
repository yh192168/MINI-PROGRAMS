#include "../reference/tetris.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void clear_game(Tetris *g) {
    memset(g, 0, sizeof *g);
    g->rng = 1;
    g->piece = 1; /* O */
    g->x = 3;
    g->y = 0;
}

static void test_spawn_and_bounds(void) {
    Tetris g;
    tetris_init(&g, 1234);
    assert(!g.game_over);
    assert(g.piece < TETRIS_PIECES);
    assert(tetris_can_place(&g, g.piece, g.rotation, g.x, g.y));
    g.piece = 1; g.rotation = 0; g.x = -2; g.y = 0;
    assert(!tetris_can_place(&g, g.piece, g.rotation, g.x, g.y));
}

static void test_move_and_rotate(void) {
    Tetris g;
    clear_game(&g);
    assert(tetris_move(&g, -1, 0));
    assert(g.x == 2);
    g.x = -1;
    assert(!tetris_move(&g, -1, 0));
    g.piece = 2; g.x = 3; g.y = 0; g.rotation = 0;
    assert(tetris_rotate(&g));
    assert(g.rotation == 1);
    g.piece = 1; g.rotation = 0;
    assert(tetris_rotate(&g));
    assert(g.rotation == 0);
}

static void test_clear_lines_and_score(void) {
    Tetris g;
    int x;
    clear_game(&g);
    for (x = 0; x < TETRIS_WIDTH; ++x) g.board[19][x] = 1;
    g.board[19][4] = 0;
    assert(tetris_clear_lines(&g) == 0);
    g.board[19][4] = 1;
    assert(tetris_clear_lines(&g) == 1);
    assert(g.score == 100);
    for (x = 0; x < TETRIS_WIDTH; ++x) assert(g.board[19][x] == 0);
}

static void test_lock_and_drop(void) {
    Tetris g;
    int x, y, cells = 0;
    clear_game(&g);
    g.piece = 1; g.x = 3; g.y = 18; g.rotation = 0;
    assert(!tetris_can_place(&g, g.piece, 0, g.x, g.y + 1));
    tetris_lock_piece(&g);
    for (y = 0; y < TETRIS_HEIGHT; ++y)
        for (x = 0; x < TETRIS_WIDTH; ++x)
            cells += !!g.board[y][x];
    assert(cells == 4);
    assert(!g.game_over);
}

static void test_hard_drop(void) {
    Tetris g;
    int x,y,cells=0;
    clear_game(&g);
    assert(tetris_hard_drop(&g));
    for(y=0;y<TETRIS_HEIGHT;y++)
        for(x=0;x<TETRIS_WIDTH;x++) cells+=!!g.board[y][x];
    assert(cells==4);
    assert(g.board[18][4]&&g.board[18][5]);
    assert(g.board[19][4]&&g.board[19][5]);
}

static void test_spawn_collision_game_over(void) {
    Tetris g;
    clear_game(&g);
    g.y = 18;
    for (int y = 0; y < 2; ++y)
        for (int x = 3; x < 7; ++x) g.board[y][x] = 1;
    tetris_lock_piece(&g);
    assert(g.game_over);
}

int main(void) {
    test_spawn_and_bounds();
    test_move_and_rotate();
    test_clear_lines_and_score();
    test_lock_and_drop();
    test_hard_drop();
    test_spawn_collision_game_over();
    puts("Tetris reference tests passed");
    return 0;
}
