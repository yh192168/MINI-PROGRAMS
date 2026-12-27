#include <dosmc.h>
#include "shogi.h"

static Position game;
static int pending_lf;
static const char names[] = ".PLNSGBRKTMCVHD";

static int read_line(char *s, int cap);
static int square(char file, char rank, uint8_t *out);
static int generated(Move move);
static int apply_human(const char *s, int n);
static void show_board(void);
static void show_hand(int side);
static int cpu_reply(char *text);
static int format_move(Move move, char *text);
static int format_drop(Drop drop, char *text);

/* Keep _start as the first function: dosmc can place it at COM offset 100h. */
void _start(void)
{
    char input[6];
    char move[6];
    int n;

    position_start(&game);
    puts("SHOGI (B:YOU W:CPU)");
    show_board();
    show_hand(0);
    show_hand(1);

    for (;;) {
        if (!position_has_legal_move(&game)) {
            puts("END");
            break;
        }
        oputs("> ");
        n = read_line(input, sizeof(input));
        if (n <= 0)
            break;
        if (n == 1 && input[0] == 'q')
            break;
        if (!apply_human(input, n)) {
            puts("ILLEGAL");
            continue;
        }
        n = cpu_reply(move);
        if (!n) {
            puts("WIN");
            show_board();
            show_hand(0);
            show_hand(1);
            break;
        }
        oputs("CPU: ");
        for (int i = 0; i < n; ++i)
            putchar(move[i]);
        oputcrlf();
        show_board();
        show_hand(0);
        show_hand(1);
    }
}

static int read_line(char *s, int cap)
{
    int n = 0;
    int bad = 0;
    int first = 1;
    int c;

    for (;;) {
        c = getchar();
        if (first && pending_lf) {
            pending_lf = 0;
            if (c == '\n') {
                first = 0;
                continue;
            }
        }
        first = 0;
        if (c < 0)
            return n ? n : 0;
        if (c == '\r') {
            pending_lf = 1;
            break;
        }
        if (c == '\n')
            break;
        if (n + 1 < cap)
            s[n++] = (char)c;
        else
            bad = 1;
    }
    s[n] = 0;
    return bad ? -1 : n;
}

static int square(char file, char rank, uint8_t *out)
{
    if (file < '1' || file > '9' || rank < 'a' || rank > 'i')
        return 0;
    *out = (uint8_t)((rank - 'a') * 9 + '9' - file);
    return 1;
}

#ifdef MINI_SHOGI_TRUST_GENERATED_MOVES
static int generated(Move move)
{
    Move candidates[SHOGI_MAX_MOVES];
    int count = generate_pseudo_legal(&game, candidates, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;
    for (int i = 0; i < count; ++i)
        if (candidates[i].from == move.from &&
            candidates[i].to == move.to)
            return 1;
    return 0;
}
#else
static int generated(Move move)
{
    (void)move;
    return 1;
}
#endif

static int apply_human(const char *s, int n)
{
    if (n == 4 && s[1] == '*') {
        Drop d;
        int kind;
        for (kind = PAWN; kind <= ROOK && s[0] != names[kind]; ++kind) {}
        if (kind > ROOK || !square(s[2], s[3], &d.to))
            return 0;
        d.kind = (uint8_t)kind;
        return position_apply_drop_if_king_safe(&game, d);
    }
    if ((n != 4 && n != 5) || (n == 5 && s[4] != '+'))
        return 0;
    {
        Move m;
        uint8_t from, to;
        if (!square(s[0], s[1], &from) || !square(s[2], s[3], &to))
            return 0;
        m.from = from;
        m.to = to;
        m.promote = (uint8_t)(n == 5);
        if (!generated(m))
            return 0;
        return position_apply_legal_move(&game, m);
    }
}

static void show_board(void)
{
    char row[10];
    puts("  987654321");
    for (int r = 0; r < 9; ++r) {
        row[0] = (char)('a' + r);
        for (int f = 0; f < 9; ++f) {
            unsigned p = game.board[r * 9 + 8 - f];
            char c = names[PIECE_KIND(p)];
            row[f + 1] = p && PIECE_SIDE(p) ? (char)(c + 32) : c;
        }
        row[9] = 0;
        puts(row);
    }
}

static void show_hand(int side)
{
    char b[30];
    int n = 0;
    b[n++] = side ? 'W' : 'B';
    b[n++] = ':';
    for (int k = 0; k < SHOGI_HAND_TYPES; ++k) {
        unsigned c = game.hand[side][k];
        if (!c)
            continue;
        b[n++] = names[k + 1];
        if (c >= 10)
            b[n++] = (char)('0' + c / 10);
        b[n++] = (char)('0' + c % 10);
    }
    if (n == 2)
        b[n++] = '-';
    b[n] = 0;
    puts(b);
}

static int format_move(Move m, char *s)
{
    s[0] = (char)('9' - m.from % 9);
    s[1] = (char)('a' + m.from / 9);
    s[2] = (char)('9' - m.to % 9);
    s[3] = (char)('a' + m.to / 9);
    if (m.promote) {
        s[4] = '+';
        return 5;
    }
    return 4;
}

static int format_drop(Drop d, char *s)
{
    s[0] = names[d.kind];
    s[1] = '*';
    s[2] = (char)('9' - d.to % 9);
    s[3] = (char)('a' + d.to / 9);
    return 4;
}

static int cpu_reply(char *text)
{
    Move move;
    Drop drop;
    int kind = position_first_legal_action(&game, &move, &drop);
    if (kind == 1)
        return format_move(move, text);
    if (kind == 2)
        return format_drop(drop, text);
    return 0;
}
