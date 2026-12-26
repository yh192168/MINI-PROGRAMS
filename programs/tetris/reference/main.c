#define _POSIX_C_SOURCE 200809L
#include "tetris.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#include <time.h>

static struct termios saved_term;
static int have_term;

static void restore_terminal(void) {
    if (have_term) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &saved_term);
        fputs("\033[?25h\033[0m\n", stdout);
        fflush(stdout);
        have_term = 0;
    }
}

static int cell(const Tetris *g, int x, int y) {
    int px, py;
    if (x < 0 || x >= TETRIS_WIDTH || y < 0 || y >= TETRIS_HEIGHT) return 0;
    if (g->board[y][x]) return 1;
    for (py = 0; py < 4; ++py) {
        for (px = 0; px < 4; ++px) {
            int bx, by;
            static const uint8_t shapes[7][4] = {
                {15,0,0,0},{6,6,0,0},{7,2,0,0},{6,3,0,0},
                {3,6,0,0},{7,1,0,0},{7,4,0,0}
            };
            if (!(shapes[g->piece][py] & (1u << px))) continue;
            switch (g->rotation & 3) {
                case 0: bx=px; by=py; break;
                case 1: bx=3-py; by=px; break;
                case 2: bx=3-px; by=3-py; break;
                default: bx=py; by=3-px; break;
            }
            if (g->x + bx == x && g->y + by == y) return 2;
        }
    }
    return 0;
}

static void draw(const Tetris *g) {
    int x, y;
    fputs("\033[H\033[2J", stdout);
    printf("MINI TETRIS   SCORE %u   LINES %u\n", g->score, g->lines);
    fputs("+----------+\n", stdout);
    for (y = 0; y < TETRIS_HEIGHT; ++y) {
        putchar('|');
        for (x = 0; x < TETRIS_WIDTH; ++x) {
            int v = cell(g, x, y);
            putchar(v ? (v == 2 ? '#' : 'X') : ' ');
        }
        fputs("|\n", stdout);
    }
    fputs("+----------+\n←/→ move  ↑ rotate  ↓ soft drop  Space hard drop  Q quit\n", stdout);
    if (g->game_over) fputs("GAME OVER — press Q\n", stdout);
    fflush(stdout);
}

static void sleep_tick(void) {
    struct timespec ts = { 0, 450000000L };
    nanosleep(&ts, NULL);
}

int main(void) {
    Tetris game;
    struct termios raw;
    if (!isatty(STDIN_FILENO) || tcgetattr(STDIN_FILENO, &saved_term) != 0) {
        fputs("Tetris requires a terminal.\n", stderr);
        return 2;
    }
    raw = saved_term;
    raw.c_lflag &= (tcflag_t)~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) != 0) return 2;
    have_term = 1;
    atexit(restore_terminal);
    fputs("\033[?25l", stdout);
    tetris_init(&game, (uint32_t)time(NULL));

    while (1) {
        fd_set set;
        struct timeval tv = { 0, 450000 };
        int ready, key = -1;
        draw(&game);
        FD_ZERO(&set);
        FD_SET(STDIN_FILENO, &set);
        ready = select(STDIN_FILENO + 1, &set, NULL, NULL, &tv);
        if (ready > 0) {
            unsigned char c;
            if (read(STDIN_FILENO, &c, 1) == 1) {
                key = c;
                if (c == 27) {
                    unsigned char seq[2];
                    if (read(STDIN_FILENO, seq, 2) == 2 && seq[0] == '[')
                        key = seq[1] == 'A' ? 'w' : seq[1] == 'B' ? 's' :
                              seq[1] == 'C' ? 'd' : seq[1] == 'D' ? 'a' : -1;
                }
            }
        }
        if (key == 'q' || key == 'Q') break;
        if (!game.game_over) {
            if (key == 'a') tetris_move(&game, -1, 0);
            else if (key == 'd') tetris_move(&game, 1, 0);
            else if (key == 's') tetris_move(&game, 0, 1);
            else if (key == 'w') tetris_rotate(&game);
            else if (key == ' ') tetris_hard_drop(&game);
            tetris_tick(&game);
        }
        if (ready == 0) sleep_tick();
    }
    return 0;
}
