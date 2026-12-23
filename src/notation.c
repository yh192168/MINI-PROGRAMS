#include "shogi.h"

#include <limits.h>
#include <stddef.h>
#ifndef MINI_SHOGI_FREESTANDING
#include <ctype.h>
#include <string.h>
#endif

#ifndef MINI_SHOGI_STARTPOS_ONLY
static int read_token(const char **cursor, char *out, size_t capacity)
{
    const char *start;
    size_t length;

    while (**cursor && isspace((unsigned char)**cursor))
        ++*cursor;
    if (**cursor == '\0')
        return 0;

    start = *cursor;
    while (**cursor && !isspace((unsigned char)**cursor))
        ++*cursor;
    length = (size_t)(*cursor - start);
    if (length + 1 > capacity)
        return 0;

    memcpy(out, start, length);
    out[length] = '\0';
    return 1;
}

static int no_more_tokens(const char *cursor)
{
    while (*cursor && isspace((unsigned char)*cursor))
        ++cursor;
    return *cursor == '\0';
}

#endif

static int base_piece_kind(char c)
{
#ifdef MINI_SHOGI_FREESTANDING
    /* USI drops use uppercase piece letters in the start-position profile. */
#else
    c = (char)toupper((unsigned char)c);
#endif
    switch (c) {
    case 'P': return PAWN;
    case 'L': return LANCE;
    case 'N': return KNIGHT;
    case 'S': return SILVER;
    case 'G': return GOLD;
    case 'B': return BISHOP;
    case 'R': return ROOK;
    case 'K': return KING;
    default: return 0;
    }
}

#ifndef MINI_SHOGI_STARTPOS_ONLY
static int promoted_piece_kind(int kind)
{
    switch (kind) {
    case PAWN: return PRO_PAWN;
    case LANCE: return PRO_LANCE;
    case KNIGHT: return PRO_KNIGHT;
    case SILVER: return PRO_SILVER;
    case BISHOP: return HORSE;
    case ROOK: return DRAGON;
    default: return 0;
    }
}

static int parse_sfen_board(Position *position, const char *board)
{
    int rank = 0;
    int file = 0;
    int kings[2] = {0, 0};
    int previous_was_digit = 0;

    for (size_t i = 0; board[i] != '\0'; ++i) {
        char c = board[i];
        int kind;
        int side;

        if (c == '/') {
            if (file != 9 || rank >= 8)
                return 0;
            ++rank;
            file = 0;
            previous_was_digit = 0;
            continue;
        }

        if (c >= '1' && c <= '9') {
            if (previous_was_digit)
                return 0;
            file += c - '0';
            if (file > 9)
                return 0;
            previous_was_digit = 1;
            continue;
        }

        previous_was_digit = 0;
        if (file >= 9)
            return 0;

        if (c == '+') {
            if (board[i + 1] == '\0')
                return 0;
            kind = promoted_piece_kind(base_piece_kind(board[++i]));
            if (kind == 0)
                return 0;
            c = board[i];
        } else {
            kind = base_piece_kind(c);
            if (kind == 0)
                return 0;
        }

        if (!isalpha((unsigned char)c))
            return 0;
        side = isupper((unsigned char)c) ? 0 : 1;
        BOARD_SET(position, rank * 9 + file, MAKE_PIECE(side, kind));
        if (kind == KING)
            ++kings[side];
        ++file;
    }

    return rank == 8 && file == 9 && kings[0] == 1 && kings[1] == 1;
}

static int parse_sfen_hands(Position *position, const char *hands)
{
    const char *cursor = hands;

    if (strcmp(hands, "-") == 0)
        return 1;

    if (*cursor == '\0')
        return 0;

    while (*cursor) {
        unsigned int count = 0;
        char piece;
        int kind;
        int side;

        if (isdigit((unsigned char)*cursor)) {
            do {
                unsigned int digit = (unsigned int)(*cursor - '0');
                if (count > (UINT8_MAX - digit) / 10U)
                    return 0;
                count = count * 10U + digit;
                ++cursor;
            } while (isdigit((unsigned char)*cursor));
            if (count == 0)
                return 0;
        } else {
            count = 1;
        }

        if (*cursor == '\0')
            return 0;
        piece = *cursor++;
        if (!isalpha((unsigned char)piece))
            return 0;
        kind = base_piece_kind(piece);
        if (kind < PAWN || kind > ROOK)
            return 0;
        side = isupper((unsigned char)piece) ? 0 : 1;

        if (count > (unsigned int)(UINT8_MAX -
                                  position->hand[side][kind - PAWN]))
            return 0;
        position->hand[side][kind - PAWN] =
            (uint8_t)(position->hand[side][kind - PAWN] + count);
    }
    return 1;
}

static int parse_positive_number(const char *text, uint32_t *value_out)
{
    uint32_t value = 0;

    if (text == NULL || value_out == NULL || *text == '\0')
        return 0;
    for (const char *p = text; *p; ++p) {
        unsigned int digit;
        if (*p < '0' || *p > '9')
            return 0;
        digit = (unsigned int)(*p - '0');
        if (value > (UINT32_MAX - digit) / 10U)
            return 0;
        value = value * 10U + digit;
    }
    if (value == 0)
        return 0;
    *value_out = value;
    return 1;
}

int position_from_sfen(Position *p, const char *sfen)
{
    char board[128];
    char turn[8];
    char hands[128];
    char move_number[32];
    const char *cursor = sfen;
    Position next = {0};

    if (p == NULL || sfen == NULL)
        return 0;
    if (!read_token(&cursor, board, sizeof(board)) ||
        !read_token(&cursor, turn, sizeof(turn)) ||
        !read_token(&cursor, hands, sizeof(hands)) ||
        !read_token(&cursor, move_number, sizeof(move_number)) ||
        !no_more_tokens(cursor))
        return 0;

    if (strlen(turn) != 1 || (turn[0] != 'b' && turn[0] != 'w'))
        return 0;
    if (!parse_positive_number(move_number, &next.move_number))
        return 0;
    if (!parse_sfen_board(&next, board) ||
        !parse_sfen_hands(&next, hands))
        return 0;

    next.side_to_move = (uint8_t)(turn[0] == 'w');
    *p = next;
    return 1;
}

#endif

static int parse_usi_square(char file_char, char rank_char, uint8_t *square)
{
    int file;
    int rank;

    if (file_char < '1' || file_char > '9' ||
        rank_char < 'a' || rank_char > 'i')
        return 0;
    file = '9' - file_char;
    rank = rank_char - 'a';
    *square = (uint8_t)(rank * 9 + file);
    return 1;
}

int position_apply_usi_move(Position *p, const char *token)
{
    size_t length;

    if (p == NULL || token == NULL)
        return 0;
    length = 0;
    while (token[length] != '\0')
        ++length;

    if (length == 4 && token[1] == '*') {
        Drop drop;
        int kind;

        if (token[0] < 'A' || token[0] > 'Z')
            return 0;
        kind = base_piece_kind(token[0]);
        if (kind < PAWN || kind > ROOK ||
            !parse_usi_square(token[2], token[3], &drop.to))
            return 0;
        drop.kind = (uint8_t)kind;
        return position_apply_drop_if_king_safe(p, drop);
    }

    if (length != 4 && length != 5)
        return 0;
    if (length == 5 && token[4] != '+')
        return 0;

    {
        Move move;
        uint8_t from;
        uint8_t to;

        if (!parse_usi_square(token[0], token[1], &from) ||
            !parse_usi_square(token[2], token[3], &to))
            return 0;
        move.from = from;
        move.to = to;
        move.promote = (uint8_t)(length == 5);
        return position_apply_legal_move(p, move);
    }
}

int format_usi_move(Move move, char out[6])
{
    if (out == NULL || move.from >= SHOGI_SQUARES ||
        move.to >= SHOGI_SQUARES || move.from == move.to ||
        move.promote > 1)
        return 0;

    out[0] = (char)('9' - move.from % 9);
    out[1] = (char)('a' + move.from / 9);
    out[2] = (char)('9' - move.to % 9);
    out[3] = (char)('a' + move.to / 9);
    if (move.promote) {
        out[4] = '+';
        out[5] = '\0';
    } else {
        out[4] = '\0';
    }
    return 1;
}

int format_usi_drop(Drop drop, char out[5])
{
    static const char letters[SHOGI_HAND_TYPES] = {
        'P', 'L', 'N', 'S', 'G', 'B', 'R'
    };

    if (out == NULL || drop.to >= SHOGI_SQUARES ||
        drop.kind < PAWN || drop.kind > ROOK)
        return 0;

    out[0] = letters[drop.kind - PAWN];
    out[1] = '*';
    out[2] = (char)('9' - drop.to % 9);
    out[3] = (char)('a' + drop.to / 9);
    out[4] = '\0';
    return 1;
}
