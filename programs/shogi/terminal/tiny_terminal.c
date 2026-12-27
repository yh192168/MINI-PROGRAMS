#include "shogi.h"

static Position game;

#ifdef MINI_SHOGI_SHARED_SYSCALL
static int io(unsigned fd, void *p, unsigned n) __attribute__((noinline));
static int io(unsigned fd, void *p, unsigned n)
{
    int r;
#if defined(__i386__)
    __asm__ volatile("int $0x80" : "=a"(r) : "0"(fd + 3), "b"(fd), "c"(p), "d"(n) : "memory");
#else
    __asm__ volatile("syscall" : "=a"(r) : "0"(fd), "D"(fd), "S"(p), "d"(n) : "rcx", "r11", "memory");
#endif
    return r;
}
#define rd(p,n) io(0, p, n)
#define wr(p,n) io(1, (void *)(p), n)
#else
static int rd(void *p, unsigned n)
{
    int r;
#if defined(__i386__)
    __asm__ volatile("int $0x80" : "=a"(r) : "0"(3), "b"(0), "c"(p), "d"(n) : "memory");
#else
    __asm__ volatile("syscall" : "=a"(r) : "0"(0), "D"(0), "S"(p), "d"(n) : "rcx", "r11", "memory");
#endif
    return r;
}

static int wr(const void *p, unsigned n)
{
    int r;
#if defined(__i386__)
    __asm__ volatile("int $0x80" : "=a"(r) : "0"(4), "b"(1), "c"(p), "d"(n) : "memory");
#else
    __asm__ volatile("syscall" : "=a"(r) : "0"(1), "D"(1), "S"(p), "d"(n) : "rcx", "r11", "memory");
#endif
    return r;
}
#endif

static void out(const char *s, unsigned n)
{
#ifdef MINI_SHOGI_SINGLE_WRITE
    (void)wr(s, n);
#else
    while (n) {
        int k = wr(s, n);
        if (k <= 0) return;
        s += k;
        n -= (unsigned)k;
    }
#endif
}

#define puts1(s) out((s), sizeof(s) - 1)

static int line(char *s, int cap)
{
    int n = 0, bad = 0;
    for (;;) {
        char c;
        int r = rd(&c, 1);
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
    char row[11];
    puts1("  987654321\n");
    for (int r = 0; r < 9; ++r) {
        row[0] = (char)('a' + r);
        for (int f = 0; f < 9; ++f)
            row[f + 1] = glyph(game.board[r * 9 + 8 - f]);
        row[10] = '\n';
        out(row, sizeof(row));
    }
}

static void hand(int side)
{
    char b[32];
    int n = 0;
    b[n++] = side ? 'W' : 'B';
    b[n++] = ':';
    for (int k = 0; k < SHOGI_HAND_TYPES; ++k) {
        unsigned c = game.hand[side][k];
        if (!c) continue;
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

static int apply_human(const char *s, unsigned n)
{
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

static int format_move(Move m, char *s)
{
    s[0] = (char)('9' - m.from % 9);
    s[1] = (char)('a' + m.from / 9);
    s[2] = (char)('9' - m.to % 9);
    s[3] = (char)('a' + m.to / 9);
    if (m.promote) { s[4] = '+'; return 5; }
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

static int reply(char *text)
{
    Move move;
    Drop drop;
    int kind = position_first_legal_action(&game, &move, &drop);
    if (kind == 1) {
        return format_move(move, text);
    }
    if (kind == 2) {
        return format_drop(drop, text);
    }
    return 0;
}

int tiny_terminal_main(void)
{
    char input[6], move[6];
    position_start(&game);
    puts1("SHOGI (B:you W:CPU)\n");
    board();
    hand(0); hand(1);
    for (;;) {
        int n;
        if (!position_has_legal_move(&game)) {
            puts1("Mate.\n");
            break;
        }
        puts1("> ");
        n = line(input, sizeof(input));
        if (!n) break;
        if (n < 0 || (n == 1 && input[0] == 'q')) {
            if (n < 0) puts1("Illegal move.\n");
            else break;
            continue;
        }
        if (!apply_human(input, (unsigned)n)) {
            puts1("Illegal move.\n");
            continue;
        }
        n = reply(move);
        if (!n) {
            puts1("Win.\n");
            board(); hand(0); hand(1);
            break;
        }
        puts1("CPU: ");
        out(move, (unsigned)n);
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
