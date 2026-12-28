#include "shogi.h"

static Position game;

#ifdef MINI_SHOGI_SHARED_CANDIDATE_BUFFER
static union {
    Move moves[SHOGI_MAX_BOARD_MOVES];
    Drop drops[SHOGI_MAX_DROP_MOVES];
} shared_candidates;
#endif

#ifdef MINI_SHOGI_TRUST_GENERATED_DROPS
int position_is_pseudo_legal_drop(const Position *p, Drop drop);
#endif

#ifdef MINI_SHOGI_DOS_TEST_IO
static char dos_test_input[128];
static unsigned int dos_test_input_len;
static unsigned int dos_test_input_pos;
static unsigned short dos_test_output_handle;
static unsigned short dos_test_debug[8];
#endif

#ifdef MINI_SHOGI_DOS16
typedef unsigned int io_count_t;
typedef int io_result_t;
#else
typedef unsigned long io_count_t;
typedef long io_result_t;
#endif

static io_result_t rd(void *p, io_count_t n)
{
    io_result_t r;
#ifdef MINI_SHOGI_DOS_TEST_IO
    if (!n || dos_test_input_pos >= dos_test_input_len) return 0;
    *(char *)p = dos_test_input[dos_test_input_pos++];
    return 1;
#elif defined(MINI_SHOGI_DOS16)
    __asm__ volatile("int $0x21" : "=a"(r)
                     : "0"(0x3f00), "b"(0), "c"(n), "d"(p)
                     : "cc", "memory");
#elif defined(MINI_SHOGI_I386)
    __asm__ volatile("int $0x80" : "=a"(r)
                     : "0"(3L), "b"(0L), "c"(p), "d"(n)
                     : "memory");
#else
    __asm__ volatile("syscall" : "=a"(r)
                     : "0"(0L), "D"(0L), "S"(p), "d"(n)
                     : "rcx", "r11", "memory");
#endif
    return r;
}

#ifdef MINI_SHOGI_DOS_TEST_IO
static unsigned int dos21(unsigned int ax, unsigned int bx,
                          unsigned int cx, void *dx)
{
    unsigned int flags;
    __asm__ volatile("int $0x21\n\tpushf\n\tpopw %0"
                     : "=m"(flags), "+a"(ax)
                     : "b"(bx), "c"(cx), "d"(dx)
                     : "cc", "memory");
    return (flags & 1) ? 0xffffu : ax;
}

void dos_test_setup(void)
{
    static char input_name[] = "INPUT.TXT";
    static char output_name[] = "OUTPUT.TXT";
    unsigned int h;

    dos_test_debug[0] = 0xffffu;
    dos_test_debug[1] = 0xffffu;
    dos_test_debug[2] = 0;
    dos_test_debug[3] = 0xffffu;
    dos_test_debug[4] = 0;
    dos_test_debug[5] = 0;
    dos_test_debug[6] = 0;
    dos_test_debug[7] = 0xffffu;
    dos_test_output_handle = 0xffffu;
    dos_test_output_handle = (unsigned short)dos21(0x3c00u, 0, 0, output_name);
    dos_test_debug[0] = dos_test_output_handle;
    dos_test_input_pos = 0;
    dos_test_input_len = 0;

    h = dos21(0x3d00u, 0, 0, input_name);
    dos_test_debug[1] = (unsigned short)h;
    if (h == 0xffffu) return;
    dos_test_input_len = dos21(0x3f00u, h, sizeof(dos_test_input), dos_test_input);
    dos_test_debug[2] = (unsigned short)dos_test_input_len;
    dos_test_debug[3] = (unsigned short)dos21(0x3e00u, h, 0, 0);
    dos_test_debug[4] = (unsigned char)dos_test_input[0];
    dos_test_debug[5] = (unsigned char)dos_test_input[1];
    dos_test_debug[6] = dos_test_input_len;
}

void dos_test_finish(void)
{
    static char state_name[] = "STATE.BIN";
    unsigned int h;
    dos_test_debug[4] = dos_test_input_pos;
    dos_test_debug[5] = dos_test_input_len;
    dos_test_debug[6] = (unsigned char)dos_test_input[0];
    dos_test_debug[7] = dos_test_output_handle;
    h = dos21(0x3c00u, 0, 0, state_name);
    if (h != 0xffffu) {
        dos21(0x4000u, h, sizeof(dos_test_debug), dos_test_debug);
        dos21(0x3e00u, h, 0, 0);
    }
    if (dos_test_output_handle != 0xffffu)
        dos21(0x3e00u, dos_test_output_handle, 0, 0);
}
#endif

static io_result_t wr(const void *p, io_count_t n)
{
    io_result_t r;
#ifdef MINI_SHOGI_DOS_TEST_IO
    if (dos_test_output_handle == 0xffffu) return -1;
    return (io_result_t)dos21(0x4000u, dos_test_output_handle,
                              (unsigned int)n, (void *)p);
#elif defined(MINI_SHOGI_DOS16)
    __asm__ volatile("int $0x21" : "=a"(r)
                     : "0"(0x4000), "b"(1), "c"(n), "d"(p)
                     : "cc", "memory");
#elif defined(MINI_SHOGI_I386)
    __asm__ volatile("int $0x80" : "=a"(r)
                     : "0"(4L), "b"(1L), "c"(p), "d"(n)
                     : "memory");
#else
    __asm__ volatile("syscall" : "=a"(r)
                     : "0"(1L), "D"(1L), "S"(p), "d"(n)
                     : "rcx", "r11", "memory");
#endif
    return r;
}

static void out(const char *s, io_count_t n)
{
    while (n) {
        io_result_t k = wr(s, n);
        if (k <= 0) return;
        s += k;
        n -= (io_count_t)k;
    }
}

static void puts1(const char *s)
{
    io_count_t n = 0;
    while (s[n]) ++n;
    out(s, n);
}

static int line(char *s, int cap)
{
    int n = 0, bad = 0;
    for (;;) {
        char c;
        io_result_t r = rd(&c, 1);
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
#ifdef MINI_SHOGI_FAST_GLYPH
    char c = names[PIECE_KIND(p)];
    return PIECE_SIDE(p) ? (char)(c + 32) : c;
#else
    unsigned k = PIECE_KIND(p);
    char c = k < sizeof(names) - 1 ? names[k] : '?';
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
    out(b, (io_count_t)n);
}

static int square(char f, char r, uint8_t *s)
{
#ifdef MINI_SHOGI_FAST_SQUARE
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

static int apply_human(const char *s, int n)
{
    if (n == 4 && s[1] == '*') {
        static const char pieces[] = "PLNSGBR";
        Drop d;
        int k;
        for (k = 0; k < 7 && s[0] != pieces[k]; ++k) {}
        if (k == 7 || !square(s[2], s[3], &d.to)) return 0;
        d.kind = (uint8_t)(k + PAWN);
#ifdef MINI_SHOGI_TRUST_GENERATED_DROPS
        if (!position_is_pseudo_legal_drop(&game, d)) return 0;
#endif
        return position_apply_drop_if_king_safe(&game, d);
    }
    if ((n != 4 && n != 5) || (n == 5 && s[4] != '+')) return 0;
    {
#ifdef MINI_SHOGI_SHARED_CANDIDATE_BUFFER
#define HUMAN_CANDIDATES shared_candidates.moves
#else
        Move candidates[SHOGI_MAX_BOARD_MOVES];
#define HUMAN_CANDIDATES candidates
#endif
        Move m;
        uint8_t from, to;
        int count, i;
        if (!square(s[0], s[1], &from) || !square(s[2], s[3], &to)) return 0;
        m.from = from;
        m.to = to;
        m.promote = (uint8_t)(n == 5);
        count = generate_pseudo_legal(&game, HUMAN_CANDIDATES, SHOGI_MAX_BOARD_MOVES);
#ifndef MINI_SHOGI_ASSUME_MOVE_CAPACITY
        if (count < 0 || count > SHOGI_MAX_BOARD_MOVES) return 0;
#endif
        for (i = 0; i < count; ++i)
            if (HUMAN_CANDIDATES[i].from == from && HUMAN_CANDIDATES[i].to == to)
                return position_apply_legal_move(&game, m);
#undef HUMAN_CANDIDATES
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

static int reply(Position *p, char *text
#ifdef MINI_SHOGI_REPLY_DRY_RUN
                 , int commit
#endif
)
{
#ifdef MINI_SHOGI_SHARED_CANDIDATE_BUFFER
#define MOVE_CANDIDATES shared_candidates.moves
#define DROP_CANDIDATES shared_candidates.drops
#elif defined(MINI_SHOGI_REUSE_MOVE_DROP_BUFFER)
    union {
        Move moves[SHOGI_MAX_BOARD_MOVES];
        Drop drops[SHOGI_MAX_DROP_MOVES];
    } candidates;
#define MOVE_CANDIDATES candidates.moves
#define DROP_CANDIDATES candidates.drops
#else
    Move moves[SHOGI_MAX_BOARD_MOVES];
    Drop drops[SHOGI_MAX_DROP_MOVES];
#define MOVE_CANDIDATES moves
#define DROP_CANDIDATES drops
#endif
    int n = generate_pseudo_legal(p, MOVE_CANDIDATES, SHOGI_MAX_BOARD_MOVES);
#ifndef MINI_SHOGI_ASSUME_MOVE_CAPACITY
    if (n < 0 || n > SHOGI_MAX_BOARD_MOVES) return 0;
#endif
    for (int i = 0; i < n; ++i) {
#if defined(MINI_SHOGI_REPLY_DRY_RUN)
        if (commit) {
            MOVE_CANDIDATES[i].promote = 0;
            if (position_apply_legal_move(p, MOVE_CANDIDATES[i])) {
                format_move(MOVE_CANDIDATES[i], text);
                return 1;
            }
        } else {
            Position next = *p;
            MOVE_CANDIDATES[i].promote = 0;
            if (position_apply_legal_move(&next, MOVE_CANDIDATES[i]))
                return 1;
        }
        if (commit) {
            MOVE_CANDIDATES[i].promote = 1;
            if (position_apply_legal_move(p, MOVE_CANDIDATES[i])) {
                format_move(MOVE_CANDIDATES[i], text);
                return 1;
            }
        } else {
            Position next = *p;
            MOVE_CANDIDATES[i].promote = 1;
            if (position_apply_legal_move(&next, MOVE_CANDIDATES[i]))
                return 1;
        }
#elif defined(MINI_SHOGI_DIRECT_REPLY_APPLY)
        MOVE_CANDIDATES[i].promote = 0;
        if (position_apply_legal_move(p, MOVE_CANDIDATES[i])) {
            format_move(MOVE_CANDIDATES[i], text);
            return 1;
        }
        MOVE_CANDIDATES[i].promote = 1;
        if (position_apply_legal_move(p, MOVE_CANDIDATES[i])) {
            format_move(MOVE_CANDIDATES[i], text);
            return 1;
        }
#else
        Position next = *p;
        MOVE_CANDIDATES[i].promote = 0;
        if (position_apply_legal_move(&next, MOVE_CANDIDATES[i])) {
            *p = next;
            format_move(MOVE_CANDIDATES[i], text);
            return 1;
        }
        next = *p;
        MOVE_CANDIDATES[i].promote = 1;
        if (position_apply_legal_move(&next, MOVE_CANDIDATES[i])) {
            *p = next;
            format_move(MOVE_CANDIDATES[i], text);
            return 1;
        }
#endif
    }
    n = generate_pseudo_legal_drops(p, DROP_CANDIDATES, SHOGI_MAX_DROP_MOVES);
#ifndef MINI_SHOGI_ASSUME_MOVE_CAPACITY
    if (n < 0 || n > SHOGI_MAX_DROP_MOVES) return 0;
#endif
    for (int i = 0; i < n; ++i) {
#if defined(MINI_SHOGI_REPLY_DRY_RUN)
        if (commit) {
            if (position_apply_drop_if_king_safe(p, DROP_CANDIDATES[i])) {
                format_drop(DROP_CANDIDATES[i], text);
                return 1;
            }
        } else {
            Position next = *p;
            if (position_apply_drop_if_king_safe(&next, DROP_CANDIDATES[i]))
                return 1;
        }
#elif defined(MINI_SHOGI_DIRECT_REPLY_APPLY)
        if (position_apply_drop_if_king_safe(p, DROP_CANDIDATES[i])) {
            format_drop(DROP_CANDIDATES[i], text);
            return 1;
        }
#else
        Position next = *p;
        if (position_apply_drop_if_king_safe(&next, DROP_CANDIDATES[i])) {
            *p = next;
            format_drop(DROP_CANDIDATES[i], text);
            return 1;
        }
#endif
    }
#undef MOVE_CANDIDATES
#undef DROP_CANDIDATES
    return 0;
}

int tiny_terminal_main(void)
{
    char input[6], move[6];
    position_start(&game);
    board();
    hand(0); hand(1);
    for (;;) {
        int n;
#ifdef MINI_SHOGI_REPLY_DRY_RUN
        if (!reply(&game, move, 0)) {
            puts1("Mate\n");
            break;
        }
#elif defined(MINI_SHOGI_SHARE_MOVE_SEARCH)
        {
            Position probe = game;
            if (!reply(&probe, move)) {
                puts1("Mate\n");
                break;
            }
        }
#else
        if (!position_has_legal_move(&game)) {
            puts1("Mate\n");
            break;
        }
#endif
        puts1("> ");
        n = line(input, sizeof(input));
        if (!n) break;
        if (n < 0 || input[0] == 'q') {
            if (n < 0) puts1("!\n");
            else break;
            continue;
        }
        if (!apply_human(input, n)) {
            puts1("!\n");
            continue;
        }
#ifdef MINI_SHOGI_REPLY_DRY_RUN
        if (!reply(&game, move, 1)) {
#else
        if (!reply(&game, move)) {
#endif
            puts1("Win\n");
            board(); hand(0); hand(1);
            break;
        }
        puts1("=");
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
#ifdef MINI_SHOGI_REP_STRING_ROUTINES
    void *result = d;
    __asm__ volatile("rep movsb"
                     : "+D"(d), "+S"(s), "+c"(n)
                     :
                     : "memory");
    return result;
#else
    unsigned char *a = d;
    const unsigned char *b = s;
    for (size_t i = 0; i < n; ++i) a[i] = b[i];
    return d;
#endif
}
void *memset(void *d, int v, size_t n)
{
#ifdef MINI_SHOGI_REP_STRING_ROUTINES
    void *result = d;
    __asm__ volatile("rep stosb"
                     : "+D"(d), "+c"(n)
                     : "a"((unsigned char)v)
                     : "memory");
    return result;
#else
    unsigned char *a = d;
    for (size_t i = 0; i < n; ++i) a[i] = (unsigned char)v;
    return d;
#endif
}
int memcmp(const void *a, const void *b, size_t n)
{
    const unsigned char *x = a, *y = b;
    for (size_t i = 0; i < n; ++i)
        if (x[i] != y[i]) return x[i] < y[i] ? -1 : 1;
    return 0;
}
