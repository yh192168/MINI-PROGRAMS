#include "shogi.h"

static Position game;

#ifdef MINI_SHOGI_STATIC_MOVE_BUFFERS
/* Single-threaded terminal profile: reuse pseudo-legal buffers in zero-filled BSS. */
static Move terminal_moves[SHOGI_MAX_MOVES];
static Drop terminal_drops[SHOGI_MAX_MOVES];
#endif

#if defined(__i386__)
/* Linux i386 syscall ABI: eax=number, ebx=fd, ecx=buffer, edx=count. */
static long rd(void *p, unsigned long n)
{
    long r;
    __asm__ volatile("int $0x80" : "=a"(r) : "0"(3L), "b"(0L), "c"(p), "d"(n) : "memory");
    return r;
}

static long wr(const void *p, unsigned long n)
{
    long r;
    __asm__ volatile("int $0x80" : "=a"(r) : "0"(4L), "b"(1L), "c"(p), "d"(n) : "memory");
    return r;
}
#else
/* Linux x86-64 syscall ABI: rax=number, rdi=fd, rsi=buffer, rdx=count. */
static long rd(void *p, unsigned long n)
{
    long r;
    __asm__ volatile("syscall" : "=a"(r) : "0"(0L), "D"(0L), "S"(p), "d"(n) : "rcx", "r11", "memory");
    return r;
}

static long wr(const void *p, unsigned long n)
{
    long r;
    __asm__ volatile("syscall" : "=a"(r) : "0"(1L), "D"(1L), "S"(p), "d"(n) : "rcx", "r11", "memory");
    return r;
}
#endif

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

#ifdef MINI_SHOGI_LITERAL_OUT
#define literal(s, n) out((s), (n))
#else
#define literal(s, n) puts1(s)
#endif

static int line(char *s, int cap)
{
    int n = 0, bad = 0;
    for (;;) {
        char c;
        long r = rd(&c, 1);
        if (r <= 0) return n ? n : 0;
        if (c == '\n') break;
        if (c == '\r') continue;
#if defined(MINI_SHOGI_LINE_N_LT5)
        if (n < 5) s[n++] = c;
        else bad = 1;
#elif defined(MINI_SHOGI_LINE_N_LT_CAP_MINUS_ONE)
        if (n < cap - 1) s[n++] = c;
        else bad = 1;
#else
        if (n + 1 < cap) s[n++] = c;
        else bad = 1;
#endif
    }
    s[n] = 0;
    return bad ? -1 : n;
}

static const char names[] = ".PLNSGBRKTMCVHD";

static char glyph(unsigned p)
{
    unsigned k = PIECE_KIND(p);
#ifdef MINI_SHOGI_VALID_GLYPH_CODES
    char c = names[k];
#else
    char c = k < sizeof(names) - 1 ? names[k] : '?';
#endif
#ifdef MINI_SHOGI_GLYPH_FAST
    return (char)(c | ((p & WHITE_BIT) << 1));
#else
    return p && PIECE_SIDE(p) ? (char)(c + 32) : c;
#endif
}

static void board(void)
{
#ifdef MINI_SHOGI_BATCH_BOARD_OUTPUT
    char rows[99];
    for (int r = 0; r < 9; ++r) {
        char *row = rows + r * 11;
        row[0] = (char)('a' + r);
        for (int f = 0; f < 9; ++f)
            row[1 + f] = glyph(game.board[r * 9 + 8 - f]);
        row[10] = '\n';
    }
    out(rows, sizeof(rows));
#else
    char row[11];
    for (int r = 0; r < 9; ++r) {
        row[0] = (char)('a' + r);
        for (int f = 0; f < 9; ++f)
            row[1 + f] = glyph(game.board[r * 9 + 8 - f]);
        row[10] = '\n';
        out(row, sizeof(row));
    }
#endif
}

static void hand(int side)
{
#ifdef MINI_SHOGI_HAND_COUNTS_LT20
    /* Prefix 2 + seven entries of at most 4 bytes + newline = 31. */
    char b[32];
#else
    char b[48];
#endif
    int n = 0;
    b[n++] = side ? 'W' : 'B';
    b[n++] = ':';
    for (int k = 0; k < SHOGI_HAND_TYPES; ++k) {
        unsigned c = game.hand[side][k];
        if (!c) continue;
        b[n++] = ' ';
        b[n++] = names[k + 1];
#ifdef MINI_SHOGI_HAND_COUNTS_LT20
        /* Standard-start material bounds every hand-kind count below 20. */
        if (c >= 10) {
            b[n++] = '1';
            c -= 10;
        }
        b[n++] = (char)('0' + c);
#else
        if (c >= 10) b[n++] = (char)('0' + c / 10);
        b[n++] = (char)('0' + c % 10);
#endif
    }
    if (n == 2) b[n++] = '-';
    b[n++] = '\n';
    out(b, (unsigned long)n);
}

static int square(char f, char r, uint8_t *s)
{
#ifdef MINI_SHOGI_SQUARE_UNSIGNED_RANGE
    unsigned file = (unsigned)(f - '1');
    unsigned rank = (unsigned)(r - 'a');
    if (file > 8 || rank > 8) return 0;
    *s = (uint8_t)(rank * 9 + 8 - file);
#else
    if (f < '1' || f > '9' || r < 'a' || r > 'i') return 0;
    *s = (uint8_t)((r - 'a') * 9 + '9' - f);
#endif
    return 1;
}

#ifdef MINI_SHOGI_PASS_INPUT_LENGTH
static int apply_human(const char *s, unsigned n)
#else
static int apply_human(const char *s)
#endif
{
#ifndef MINI_SHOGI_PASS_INPUT_LENGTH
    unsigned n = 0;
    while (s[n]) ++n;
#endif
    if (n == 4 && s[1] == '*') {
        Drop d;
#ifdef MINI_SHOGI_DROP_PTR_SCAN
        const char *p = names + 1;
        while (*p && *p != s[0]) ++p;
        if (!*p) return 0;
        d.kind = (uint8_t)(p - names);
#elif defined(MINI_SHOGI_DROP_SWITCH)
        switch (s[0]) {
        case 'P': d.kind = PAWN; break;
        case 'L': d.kind = LANCE; break;
        case 'N': d.kind = KNIGHT; break;
        case 'S': d.kind = SILVER; break;
        case 'G': d.kind = GOLD; break;
        case 'B': d.kind = BISHOP; break;
        case 'R': d.kind = ROOK; break;
        default: return 0;
        }
#else
        int k;
#ifdef MINI_SHOGI_REUSE_GLYPH_NAMES
        for (k = 0; k < 7 && s[0] != names[k + 1]; ++k) {}
#else
        static const char pieces[] = "PLNSGBR";
        for (k = 0; k < 7 && s[0] != pieces[k]; ++k) {}
#endif
        if (k == 7) return 0;
        d.kind = (uint8_t)(k + PAWN);
#endif
        if (!square(s[2], s[3], &d.to)) return 0;
        return position_apply_drop_if_king_safe(&game, d);
    }
    if ((n != 4 && n != 5) || (n == 5 && s[4] != '+')) return 0;
    {
#if !defined(MINI_SHOGI_USE_GENERATED_MOVE_INPUT)
        Move m;
#endif
        Move candidates[SHOGI_MAX_MOVES];
        uint8_t from, to;
        int count, i;
        if (!square(s[0], s[1], &from) || !square(s[2], s[3], &to)) return 0;
#if !defined(MINI_SHOGI_USE_GENERATED_MOVE_INPUT)
        m.from = from;
        m.to = to;
        m.promote = (uint8_t)(n == 5);
#endif
        count = generate_pseudo_legal(&game, candidates, SHOGI_MAX_MOVES);
        #ifndef MINI_SHOGI_ASSUME_MOVE_CAPACITY
        if (count < 0 || count > SHOGI_MAX_MOVES) return 0;
#endif
        for (i = 0; i < count; ++i)
            if (candidates[i].from == from && candidates[i].to == to) {
#ifdef MINI_SHOGI_USE_GENERATED_MOVE_INPUT
                candidates[i].promote = (uint8_t)(n == 5);
                return position_apply_legal_move(&game, candidates[i]);
#else
                return position_apply_legal_move(&game, m);
#endif
            }
        return 0;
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

static int reply(Position *p, char *text)
{
#ifdef MINI_SHOGI_STATIC_MOVE_BUFFERS
    Move *m = terminal_moves;
    Drop *d = terminal_drops;
#else
    Move m[SHOGI_MAX_MOVES];
    Drop d[SHOGI_MAX_MOVES];
#endif
    int n = generate_pseudo_legal(p, m, SHOGI_MAX_MOVES);
    #ifndef MINI_SHOGI_ASSUME_MOVE_CAPACITY
    if (n < 0 || n > SHOGI_MAX_MOVES) return 0;
#endif
    for (int i = 0; i < n; ++i) {
#ifdef MINI_SHOGI_REPLY_PROMOTION_LOOP
        for (unsigned promote = 0; promote < 2; ++promote) {
            Position next = *p;
            m[i].promote = promote;
            if (position_apply_legal_move(&next, m[i])) {
                *p = next;
                format_move(m[i], text);
                return 1;
            }
        }
#else
        Position next = *p;
        m[i].promote = 0;
        if (position_apply_legal_move(&next, m[i])) {
            *p = next;
            format_move(m[i], text);
            return 1;
        }
        next = *p;
        m[i].promote = 1;
        if (position_apply_legal_move(&next, m[i])) {
            *p = next;
            format_move(m[i], text);
            return 1;
        }
#endif
    }
    n = generate_pseudo_legal_drops(p, d, SHOGI_MAX_MOVES);
    #ifndef MINI_SHOGI_ASSUME_MOVE_CAPACITY
    if (n < 0 || n > SHOGI_MAX_MOVES) return 0;
#endif
    for (int i = 0; i < n; ++i) {
        Position next = *p;
        if (position_apply_drop_if_king_safe(&next, d[i])) {
            *p = next;
            format_drop(d[i], text);
            return 1;
        }
    }
    return 0;
}

int tiny_terminal_main(void)
{
    /* Longest valid USI move is 5 bytes; one NUL byte is required. */
#ifdef MINI_SHOGI_REUSE_INPUT_REPLY_BUFFER
    char input[6];
#else
    char input[6], move[6];
#endif
    position_start(&game);
    literal("SHOGI\n", 6);
    board();
    hand(0); hand(1);
    for (;;) {
        int n;
#ifdef MINI_SHOGI_SHARE_MOVE_SEARCH
        {
            Position probe = game;
#ifdef MINI_SHOGI_REUSE_INPUT_REPLY_BUFFER
            if (!reply(&probe, input)) {
#else
            if (!reply(&probe, move)) {
#endif
                literal("Mate\n", 5);
                break;
            }
        }
#else
        if (!position_has_legal_move(&game)) {
            literal("Mate\n", 5);
            break;
        }
#endif
        literal("> ", 2);
        n = line(input, sizeof(input));
        if (!n) break;
        if (n < 0 || input[0] == 'q') {
            if (n < 0) literal("!\n", 2);
            else break;
            continue;
        }
#ifdef MINI_SHOGI_PASS_INPUT_LENGTH
        if (!apply_human(input, (unsigned)n)) {
#else
        if (!apply_human(input)) {
#endif
            literal("!\n", 2);
            continue;
        }
#ifdef MINI_SHOGI_REUSE_INPUT_REPLY_BUFFER
        if (!reply(&game, input)) {
#else
        if (!reply(&game, move)) {
#endif
            literal("Win\n", 4);
            board(); hand(0); hand(1);
            break;
        }
        literal("=", 1);
#ifdef MINI_SHOGI_REUSE_INPUT_REPLY_BUFFER
#ifdef MINI_SHOGI_FIXED_REPLY_LENGTH
        out(input, input[4] == '+' ? 5 : 4);
#else
        puts1(input);
#endif
#else
#ifdef MINI_SHOGI_FIXED_REPLY_LENGTH
        out(move, move[4] == '+' ? 5 : 4);
#else
        puts1(move);
#endif
#endif
        literal("\n", 1);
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
