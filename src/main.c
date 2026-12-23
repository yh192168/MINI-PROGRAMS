#include <stdio.h>
#include <string.h>

#include "shogi.h"

#define INPUT_SIZE 8192
#define TOKEN_SEPARATORS " \t\r\n"

static char piece_char(uint8_t piece)
{
    unsigned kind = PIECE_KIND(piece);
    char c;

    switch (kind) {
    case PAWN: c = 'P'; break;
    case LANCE: c = 'L'; break;
    case KNIGHT: c = 'N'; break;
    case SILVER: c = 'S'; break;
    case GOLD: c = 'G'; break;
    case BISHOP: c = 'B'; break;
    case ROOK: c = 'R'; break;
    case KING: c = 'K'; break;
    case PRO_PAWN: c = 'T'; break;
    case PRO_LANCE: c = 'M'; break;
    case PRO_KNIGHT: c = 'C'; break;
    case PRO_SILVER: c = 'V'; break;
    case HORSE: c = 'H'; break;
    case DRAGON: c = 'D'; break;
    default: return '.';
    }
    return PIECE_SIDE(piece) ? (char)(c + ('a' - 'A')) : c;
}

static void show_board(const Position *p)
{
    puts("  9 8 7 6 5 4 3 2 1");
    for (int rank = 0; rank < 9; ++rank) {
        printf("%c ", 'a' + rank);
        for (int file = 8; file >= 0; --file)
            printf("%c ", piece_char(p->board[rank * 9 + file]));
        putchar('\n');
    }
    printf("side to move: %s\n", p->side_to_move ? "White" : "Black");
}

static int read_position_command(Position *position, char *line)
{
    Position next;
    char *token = strtok(line, TOKEN_SEPARATORS);

    if (token == NULL || strcmp(token, "position") != 0)
        return 0;

    token = strtok(NULL, TOKEN_SEPARATORS);
    if (token == NULL)
        return 0;

    if (strcmp(token, "startpos") == 0) {
        position_start(&next);
    } else if (strcmp(token, "sfen") == 0) {
        char *board = strtok(NULL, TOKEN_SEPARATORS);
        char *turn = strtok(NULL, TOKEN_SEPARATORS);
        char *hands = strtok(NULL, TOKEN_SEPARATORS);
        char *move_number = strtok(NULL, TOKEN_SEPARATORS);
        char sfen[320];

        if (board == NULL || turn == NULL || hands == NULL ||
            move_number == NULL)
            return 0;
        if (snprintf(sfen, sizeof(sfen), "%s %s %s %s",
                     board, turn, hands, move_number) >= (int)sizeof(sfen))
            return 0;
        if (!position_from_sfen(&next, sfen))
            return 0;
    } else {
        return 0;
    }

    token = strtok(NULL, TOKEN_SEPARATORS);
    if (token != NULL) {
        if (strcmp(token, "moves") != 0)
            return 0;
        while ((token = strtok(NULL, TOKEN_SEPARATORS)) != NULL)
            if (!position_apply_usi_move(&next, token))
                return 0;
    }

    *position = next;
    return 1;
}

/* Select the first legal action in generator order. This is not a search. */
static int first_legal_action(const Position *p, char out[8])
{
    Move moves[SHOGI_MAX_MOVES];
    Drop drops[SHOGI_MAX_MOVES];
    int count;

    if (p == NULL || p->side_to_move > 1)
        return 0;

    count = generate_pseudo_legal(p, moves, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;

    for (int i = 0; i < count; ++i) {
        Position next = *p;
        Move candidate = moves[i];

        candidate.promote = 0;
        if (position_apply_legal_move(&next, candidate))
            return format_usi_move(candidate, out);

        next = *p;
        candidate.promote = 1;
        if (position_apply_legal_move(&next, candidate))
            return format_usi_move(candidate, out);
    }

    count = generate_pseudo_legal_drops(p, drops, SHOGI_MAX_MOVES);
    if (count < 0 || count > SHOGI_MAX_MOVES)
        return 0;

    for (int i = 0; i < count; ++i) {
        Position next = *p;
        if (position_apply_drop_if_king_safe(&next, drops[i]))
            return format_usi_drop(drops[i], out);
    }

    return 0;
}

static void make_bestmove(const Position *position, int valid, char out[8])
{
    if (!valid || !first_legal_action(position, out))
        strcpy(out, "resign");
}

static void send_bestmove(const char *move)
{
    printf("bestmove %s\n", move);
    fflush(stdout);
}

int main(void)
{
    Position position;
    char line[INPUT_SIZE];
    char pending_move[8] = "resign";
    int position_valid = 1;
    int pending = 0;

    position_start(&position);

    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *command = strtok(line, TOKEN_SEPARATORS);

        if (command == NULL)
            continue;

        if (strcmp(command, "usi") == 0) {
            puts("id name MINI-SHOGI");
            puts("id author YH192-Studio");
            puts("usiok");
            fflush(stdout);
        } else if (strcmp(command, "isready") == 0) {
            puts("readyok");
            fflush(stdout);
        } else if (strcmp(command, "usinewgame") == 0) {
            position_start(&position);
            position_valid = 1;
            pending = 0;
        } else if (strcmp(command, "position") == 0) {
            position_valid = read_position_command(&position, line);
            if (!position_valid)
                puts("info string invalid position");
            if (pending)
                make_bestmove(&position, position_valid, pending_move);
            fflush(stdout);
        } else if (strcmp(command, "go") == 0) {
            int hold_result = 0;
            int mate_search = 0;
            char *option;

            while ((option = strtok(NULL, TOKEN_SEPARATORS)) != NULL) {
                if (strcmp(option, "ponder") == 0 ||
                    strcmp(option, "infinite") == 0)
                    hold_result = 1;
                else if (strcmp(option, "mate") == 0)
                    mate_search = 1;
            }

            if (mate_search) {
                puts("checkmate notimplemented");
                fflush(stdout);
                pending = 0;
                continue;
            }

            make_bestmove(&position, position_valid, pending_move);
            if (hold_result) {
                pending = 1;
            } else {
                pending = 0;
                send_bestmove(pending_move);
            }
        } else if (strcmp(command, "stop") == 0 ||
                   strcmp(command, "ponderhit") == 0) {
            if (pending) {
                send_bestmove(pending_move);
                pending = 0;
            }
        } else if (strcmp(command, "gameover") == 0) {
            pending = 0;
        } else if (strcmp(command, "board") == 0) {
            if (position_valid)
                show_board(&position);
            fflush(stdout);
        } else if (strcmp(command, "quit") == 0) {
            break;
        }
        /* Unrecognized commands and unsupported options are ignored. */
    }

    return 0;
}
