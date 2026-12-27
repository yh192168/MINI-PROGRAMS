#include "shogi.h"

static Position game;

static long rd(void *p, unsigned long n)
{
    long r;
#if defined(__i386__)
    __asm__ volatile("int $0x80" : "=a"(r) : "0"(3L), "b"(0L), "c"(p), "d"(n) : "memory");
#else
    __asm__ volatile("syscall" : "=a"(r) : "0"(0L), "D"(0L), "S"(p), "d"(n) : "rcx", "r11", "memory");
#endif
    return r;
}

static long wr(const void *p, unsigned long n)
{
    long r;
#if defined(__i386__)
    __asm__ volatile("int $0x80" : "=a"(r) : "0"(4L), "b"(1L), "c"(p), "d"(n) : "memory");
#else
    __asm__ volatile("syscall" : "=a"(r) : "0"(1L), "D"(1L), "S"(p), "d"(n) : "rcx", "r11", "memory");
#endif
    return r;
}

static void out(const char *s, unsigned long n)
{
    while (n) {
        long k = wr(s, n);
        if (k <= 0) return;
        s += k;
        n -= (unsigned long)k;
    }
}

static void puts1(const char *s)
{
    unsigned long n = 0;
    while (s[n]) ++n;
    out(s, n);
}

static int line(char *s, int cap)
{
    int n = 0, bad = 0;
    for (;;) {
        char c;
        long r = rd(&c, 1);
        if (r <= 0) return n ? n : 0;
        if (c == '\n') break;
        if (c == '\r') continue;
        if (n + 1 < cap) s[n++] = c;
        else bad = 1;
    }
    s[n] = 0;
    return bad ? -1 : n;
}

static const char names[] = ".PLNSGBRKTMCVHD";

static char glyph(unsigned p)
{
    unsigned k = PIECE_KIND(p);
    char c = k < sizeof(names) - 1 ? names[k] : '?';
    return p && PIECE_SIDE(p) ? (char)(c + 32) : c;
}

static void board(void)
{
    char row[21];
    puts1("  9 8 7 6 5 4 3 2 1\n");
    for (int r = 0; r < 9; ++r) {
        row[0] = (char)('a' + r);
        row[1] = ' ';
        for (int f = 0; f < 9; ++f) {
            row[2 + f * 2] = glyph(game.board[r * 9 + 8 - f]);
            row[3 + f * 2] = ' ';
        }
        row[20] = '\n';
        out(row, sizeof(row));
    }
}

static void hand(int side)
{
    char b[48];
    int n = 0;
    b[n++] = side ? 'W' : 'B';
    b[n++] = ':';
    for (int k = 0; k < SHOGI_HAND_TYPES; ++k) {
        unsigned c = game.hand[side][k];
        if (!c) continue;
        b[n++] = ' ';
        b[n++] = names[k + 1];
        if (c >= 10) b[n++] = (char)('0' + c / 10);
        b[n++] = (char)('0' + c % 10);
    }
    if (n == 2) b[n++] = '-';
    b[n++] = '\n';
    out(b, (unsigned long)n);
}

static int square(char f, char r, uint8_t *s)
{
    if (f < '1' || f > '9' || r < 'a' || r > 'i') return 0;
    *s = (uint8_t)((r - 'a') * 9 + '9' - f);
    return 1;
}

#ifdef MINI_SHOGI_TRUST_GENERATED_MOVES
/* The core's trusted profile skips repeated pseudo-legal validation.
   Keep the terminal boundary safe by matching every human move against
   the current side's generated candidates before applying it. */
static int is_generated_move(Move move)
{
    Move generated[SHOGI_MAX_MOVES];
    int count = generate_pseudo_legal(&game, generated, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES) return 0;
    for (int i = 0; i < count; ++i)
        if (generated[i].from == move.from &&
            generated[i].to == move.to)
            return 1;
    return 0;
}
#endif

static int apply_human(const char *s)
{
    unsigned n = 0;
    while (s[n]) ++n;
    if (n == 4 && s[1] == '*') {
        static const char pieces[] = "PLNSGBR";
        Drop d;
        int k;
        for (k = 0; k < 7 && s[0] != pieces[k]; ++k) {}
        if (k == 7 || !square(s[2], s[3], &d.to)) return 0;
        d.kind = (uint8_t)(k + PAWN);
        return position_apply_drop_if_king_safe(&game, d);
    }
    if ((n != 4 && n != 5) || (n == 5 && s[4] != '+')) return 0;
    {
        Move m;
        uint8_t from, to;
        if (!square(s[0], s[1], &from) || !square(s[2], s[3], &to)) return 0;
        m.from = from;
        m.to = to;
        m.promote = (uint8_t)(n == 5);
#ifdef MINI_SHOGI_TRUST_GENERATED_MOVES
        if (!is_generated_move(m)) return 0;
#endif
        return position_apply_legal_move(&game, m);
    }
}

static void format_move(Move m, char *s)
{
    s[0] = (char)('9' - m.from % 9);
    s[1] = (char)('a' + m.from / 9);
    s[2] = (char)('9' - m.to % 9);
    s[3] = (char)('a' + m.to / 9);
    if (m.promote) { s[4] = '+'; s[5] = 0; }
    else s[4] = 0;
}

static void format_drop(Drop d, char *s)
{
    s[0] = names[d.kind];
    s[1] = '*';
    s[2] = (char)('9' - d.to % 9);
    s[3] = (char)('a' + d.to / 9);
    s[4] = 0;
}

static int reply(char *text)
{
    Move m[SHOGI_MAX_MOVES];
    Drop d[SHOGI_MAX_MOVES];
    int n = generate_pseudo_legal(&game, m, SHOGI_MAX_MOVES);
    if (n < 0 || n > SHOGI_MAX_MOVES) return 0;
    for (int i = 0; i < n; ++i) {
        Position p = game;
        m[i].promote = 0;
        if (position_apply_legal_move(&p, m[i])) {
            game = p;
            format_move(m[i], text);
            return 1;
        }
        p = game;
        m[i].promote = 1;
        if (position_apply_legal_move(&p, m[i])) {
            game = p;
            format_move(m[i], text);
            return 1;
        }
    }
    n = generate_pseudo_legal_drops(&game, d, SHOGI_MAX_MOVES);
    if (n < 0 || n > SHOGI_MAX_MOVES) return 0;
    for (int i = 0; i < n; ++i) {
        Position p = game;
        if (position_apply_drop_if_king_safe(&p, d[i])) {
            game = p;
            format_drop(d[i], text);
            return 1;
        }
    }
    return 0;
}

int tiny_terminal_main(void)
{
    char input[8], move[8];
    position_start(&game);
    puts1("MINI-SHOGI / Black: you, White: computer\n");
    board();
    hand(0); hand(1);
    for (;;) {
        int n;
        if (!position_has_legal_move(&game)) {
            puts1("You are checkmated.\n");
            break;
        }
        puts1("Your move (7g7f, P*7f, q): ");
        n = line(input, sizeof(input));
        if (!n) break;
        if (n < 0 || input[0] == 'q') {
            if (n < 0) puts1("Illegal move.\n");
            else break;
            continue;
        }
        if (!apply_human(input)) {
            puts1("Illegal move.\n");
            continue;
        }
        if (!reply(move)) {
            puts1("You win.\n");
            board(); hand(0); hand(1);
            break;
        }
        puts1("Computer: ");
        puts1(move);
        puts1("\n");
        board();
        hand(0); hand(1);
    }
    return 0;
}

/* Freestanding support required by compiler-generated structure operations. */
void *memcpy(void *d, const void *s, size_t n)
{
    unsigned char *a = d;
    const unsigned char *b = s;
    for (size_t i = 0; i < n; ++i) a[i] = b[i];
    return d;
}
void *memset(void *d, int v, size_t n)
{
    unsigned char *a = d;
    for (size_t i = 0; i < n; ++i) a[i] = (unsigned char)v;
    return d;
}
int memcmp(const void *a, const void *b, size_t n)
{
    const unsigned char *x = a, *y = b;
    for (size_t i = 0; i < n; ++i)
        if (x[i] != y[i]) return x[i] < y[i] ? -1 : 1;
    return 0;
}
