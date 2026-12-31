#include "shogi.h"

static Position game;
static GameHistory history;
static int impasse_notice;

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
    out(b, (unsigned long)n);
}

static int square(char f, char r, uint8_t *s)
{
    if (f < '1' || f > '9' || r < 'a' || r > 'i') return 0;
    *s = (uint8_t)((r - 'a') * 9 + '9' - f);
    return 1;
}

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
        Move m, candidates[SHOGI_MAX_MOVES];
        uint8_t from, to;
        int count, i;
        if (!square(s[0], s[1], &from) || !square(s[2], s[3], &to)) return 0;
        m.from = from;
        m.to = to;
        m.promote = (uint8_t)(n == 5);
        count = generate_pseudo_legal(&game, candidates, SHOGI_MAX_MOVES);
        #ifndef MINI_SHOGI_ASSUME_MOVE_CAPACITY
        if (count < 0 || count > SHOGI_MAX_MOVES) return 0;
#endif
        for (i = 0; i < count; ++i)
            if (candidates[i].from == from && candidates[i].to == to)
                return position_apply_legal_move(&game, m);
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

static int record_position(void)
{
    int gave_check = position_in_check(&game, game.side_to_move);
    int result;

    if (gave_check < 0 ||
        !game_history_push(&history, &game, gave_check)) {
        puts1("History capacity or position error\n");
        return 1;
    }

    result = game_history_result(&history);
    switch (result) {
    case HISTORY_NONE:
        break;
    case HISTORY_DRAW:
        puts1("Sennichite: replay (draw)\n");
        return 1;
    case HISTORY_BLACK_LOSES:
        puts1("Black loses by continuous check; White wins\n");
        return 1;
    case HISTORY_WHITE_LOSES:
        puts1("White loses by continuous check; Black wins\n");
        return 1;
    case HISTORY_BOTH_PERPETUAL_CHECK:
        puts1("Mutual continuous check: referee adjudication required\n");
        return 1;
    default:
        puts1("Invalid game history\n");
        return 1;
    }

    if (!impasse_notice && position_impasse_due(&game) == 1) {
        puts1("500-move impasse candidate; referee adjudication required\n");
        impasse_notice = 1;
    }
    return 0;
}

static int human_declaration(void)
{
    int result = position_entering_king_declaration(&game);

    if (result == DECLARATION_WINS)
        puts1("Black wins by entering-king declaration\n");
    else if (result == DECLARATION_REPLAY)
        puts1("Entering-king declaration: replay\n");
    else if (result == DECLARATION_LOSES)
        puts1("Failed declaration: Black loses\n");
    else
        puts1("Invalid position; declaration unavailable\n");
    return 1;
}

static int computer_declaration(void)
{
    int result = position_entering_king_declaration(&game);

    if (result == DECLARATION_WINS) {
        puts1("White wins by entering-king declaration\n");
        return 1;
    }
    if (result == DECLARATION_REPLAY) {
        puts1("Entering-king declaration: replay\n");
        return 1;
    }
    if (result == DECLARATION_INVALID) {
        puts1("Invalid position; game stopped\n");
        return 1;
    }
    /* The computer does not attempt a declaration that would lose. */
    return 0;
}

static int reply(Position *p, char *text)
{
    Move m[SHOGI_MAX_MOVES];
    Drop d[SHOGI_MAX_MOVES];
    int n = generate_pseudo_legal(p, m, SHOGI_MAX_MOVES);
    #ifndef MINI_SHOGI_ASSUME_MOVE_CAPACITY
    if (n < 0 || n > SHOGI_MAX_MOVES) return 0;
#endif
    for (int i = 0; i < n; ++i) {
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
    char input[8], move[8];
    position_start(&game);
    game_history_init(&history);
    impasse_notice = 0;
    if (!game_history_push(&history, &game, 0)) {
        puts1("Unable to initialize game history\n");
        return 1;
    }

    puts1("SHOGI\n");
    board();
    hand(0); hand(1);
    for (;;) {
        int n;
        Position probe = game;

        if (!reply(&probe, move)) {
            if (position_in_check(&game, game.side_to_move))
                puts1("Checkmate: Black loses\n");
            else
                puts1("No legal move: Black loses\n");
            break;
        }

        puts1("> ");
        n = line(input, sizeof(input));
        if (!n) break;
        if (n < 0) {
            puts1("!\n");
            continue;
        }
        if (input[0] == 'q')
            break;
        if (input[0] == 'r') {
            puts1("Black resigns; White wins\n");
            break;
        }
        if (input[0] == 'd') {
            human_declaration();
            break;
        }
        if (!apply_human(input)) {
            puts1("!\n");
            continue;
        }
        if (record_position())
            break;

        if (computer_declaration())
            break;

        if (!reply(&game, move)) {
            if (position_in_check(&game, game.side_to_move))
                puts1("Checkmate: Black wins\n");
            else
                puts1("White has no legal move; Black wins\n");
            break;
        }
        puts1("=");
        puts1(move);
        puts1("\n");
        if (record_position())
            break;
        board();
        hand(0); hand(1);
    }
    game_history_destroy(&history);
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
