#include <stdio.h>
#include <string.h>

#include "shogi.h"

#define INPUT_SIZE 8192
#define TOKEN_SEPARATORS " \t\r\n"

#ifndef MINI_SHOGI_TINY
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
#endif

#ifdef MINI_SHOGI_NO_HISTORY
static int read_position_command(Position *position)
{
    Position next;
    char *token;

    if (position == NULL)
        return 0;

    token = strtok(NULL, TOKEN_SEPARATORS);
    if (token == NULL)
        return 0;

    if (strcmp(token, "startpos") == 0) {
        position_start(&next);
#ifndef MINI_SHOGI_STARTPOS_ONLY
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
#endif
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
#else
static int read_position_command(Position *position,
                                 GameHistory *history,
                                 int *history_result)
{
    Position next;
    GameHistory next_history;
    int next_result = HISTORY_NONE;
    char *token;

    if (position == NULL || history == NULL || history_result == NULL)
        return 0;

    game_history_init(&next_history);
    token = strtok(NULL, TOKEN_SEPARATORS);
    if (token == NULL)
        goto fail;

    if (strcmp(token, "startpos") == 0) {
        position_start(&next);
#ifndef MINI_SHOGI_STARTPOS_ONLY
    } else if (strcmp(token, "sfen") == 0) {
        char *board = strtok(NULL, TOKEN_SEPARATORS);
        char *turn = strtok(NULL, TOKEN_SEPARATORS);
        char *hands = strtok(NULL, TOKEN_SEPARATORS);
        char *move_number = strtok(NULL, TOKEN_SEPARATORS);
        char sfen[320];

        if (board == NULL || turn == NULL || hands == NULL ||
            move_number == NULL)
            goto fail;
        if (snprintf(sfen, sizeof(sfen), "%s %s %s %s",
                     board, turn, hands, move_number) >= (int)sizeof(sfen))
            goto fail;
        if (!position_from_sfen(&next, sfen))
            goto fail;
#endif
    } else {
        goto fail;
    }

    if (!game_history_push(&next_history, &next, 0))
        goto fail;

    token = strtok(NULL, TOKEN_SEPARATORS);
    if (token != NULL) {
        if (strcmp(token, "moves") != 0)
            goto fail;
        while ((token = strtok(NULL, TOKEN_SEPARATORS)) != NULL) {
            int gave_check;

            /* No moves may follow a repetition result in the supplied record. */
            if (next_result != HISTORY_NONE)
                goto fail;
            if (!position_apply_usi_move(&next, token))
                goto fail;

            gave_check = position_in_check(&next, next.side_to_move);
            if (gave_check < 0 ||
                !game_history_push(&next_history, &next, gave_check))
                goto fail;

            next_result = game_history_result(&next_history);
            if (next_result < 0)
                goto fail;
        }
    }

    *position = next;
    game_history_destroy(history);
    *history = next_history;
    *history_result = next_result;
    return 1;

fail:
    game_history_destroy(&next_history);
    return 0;
}
#endif

/* Select the first legal action for compact experimental builds. */
#ifndef MINI_SHOGI_USE_SEARCH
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
#endif

#ifndef MINI_SHOGI_TINY
static void print_game_result(const Position *position, int valid,
                              int history_result)
{
    if (!valid || history_result < 0) {
        puts("game result invalid");
        return;
    }

    switch (history_result) {
    case HISTORY_DRAW:
        puts("game result repetition-draw");
        return;
    case HISTORY_BLACK_LOSES:
        puts("game result black-loses-perpetual-check");
        return;
    case HISTORY_WHITE_LOSES:
        puts("game result white-loses-perpetual-check");
        return;
    case HISTORY_BOTH_PERPETUAL_CHECK:
        puts("game result unresolved-both-perpetual-check");
        return;
    default:
        break;
    }

    {
        int checkmate = position_is_checkmate(position);
        int impasse;

        if (checkmate < 0) {
            puts("game result invalid");
            return;
        }
        if (checkmate == 1) {
            puts(position->side_to_move == 0
                 ? "game result black-checkmated"
                 : "game result white-checkmated");
            return;
        }

        impasse = position_impasse_due(position);
        if (impasse < 0) {
            puts("game result invalid");
            return;
        }
        if (impasse == 1) {
            puts("game result impasse-candidate");
            return;
        }
    }

    if (position_has_legal_move(position) == 0)
        puts("game result no-legal-move");
    else
        puts("game result ongoing");
}

static void print_declaration_result(const Position *position, int valid)
{
    if (!valid) {
        puts("game declaration invalid");
        return;
    }

    switch (position_entering_king_declaration(position)) {
    case DECLARATION_WINS:
        puts("game declaration win");
        break;
    case DECLARATION_REPLAY:
        puts("game declaration replay");
        break;
    case DECLARATION_LOSES:
        puts("game declaration loses");
        break;
    default:
        puts("game declaration invalid");
        break;
    }
}

#endif

#ifdef MINI_SHOGI_USE_SEARCH
static int parse_search_depth(const char *text)
{
    unsigned int value = 0;

    if (text == NULL || *text == '\0')
        return 0;
    for (const char *p = text; *p; ++p) {
        unsigned int digit;
        if (*p < '0' || *p > '9')
            return 0;
        digit = (unsigned int)(*p - '0');
        if (value > 1000U)
            return 0;
        value = value * 10U + digit;
    }
    if (value == 0)
        return 0;
    return value > 8U ? 8 : (int)value;
}
#endif

static void make_bestmove(const Position *position, int valid,
                          int depth, char out[8])
{
#ifdef MINI_SHOGI_USE_SEARCH
    SearchResult result;

    if (valid && shogi_search_best_action(position, depth, &result)) {
        if (result.is_drop) {
            if (format_usi_drop(result.drop, out))
                return;
        } else if (format_usi_move(result.move, out)) {
            return;
        }
    }
#else
    (void)depth;
    if (valid && first_legal_action(position, out))
        return;
#endif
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
#ifndef MINI_SHOGI_NO_HISTORY
    GameHistory history;
#endif
    char line[INPUT_SIZE];
    char pending_move[8] = "resign";
    int position_valid = 1;
#ifndef MINI_SHOGI_NO_HISTORY
    int history_result = HISTORY_NONE;
#endif
    int pending = 0;
    int last_depth = 2;

    position_start(&position);
#ifndef MINI_SHOGI_NO_HISTORY
    game_history_init(&history);
    if (!game_history_push(&history, &position, 0)) {
        position_valid = 0;
        history_result = -1;
    }
#endif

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
#ifndef MINI_SHOGI_NO_HISTORY
            game_history_destroy(&history);
            game_history_init(&history);
            position_valid = game_history_push(&history, &position, 0);
            history_result = position_valid ? HISTORY_NONE : -1;
#else
            position_valid = 1;
#endif
            pending = 0;
        } else if (strcmp(command, "position") == 0) {
#ifdef MINI_SHOGI_NO_HISTORY
            position_valid = read_position_command(&position);
#else
            position_valid = read_position_command(
                &position, &history, &history_result);
#endif
            if (!position_valid) {
                puts("info string invalid position");
#ifndef MINI_SHOGI_NO_HISTORY
                game_history_destroy(&history);
                game_history_init(&history);
                history_result = -1;
#endif
            }
            if (pending)
                make_bestmove(&position, position_valid, last_depth,
                              pending_move);
            fflush(stdout);
        } else if (strcmp(command, "go") == 0) {
            int hold_result = 0;
            int mate_search = 0;
            int requested_depth = 2;
            char *option;

            while ((option = strtok(NULL, TOKEN_SEPARATORS)) != NULL) {
                if (strcmp(option, "ponder") == 0 ||
                    strcmp(option, "infinite") == 0) {
                    hold_result = 1;
                } else if (strcmp(option, "mate") == 0) {
                    mate_search = 1;
                } else if (strcmp(option, "depth") == 0) {
                    char *value = strtok(NULL, TOKEN_SEPARATORS);
#ifdef MINI_SHOGI_USE_SEARCH
                    int parsed = parse_search_depth(value);
                    if (parsed != 0)
                        requested_depth = parsed;
#else
                    (void)value;
#endif
                }
            }

            if (mate_search) {
                puts("checkmate notimplemented");
                fflush(stdout);
                pending = 0;
                continue;
            }

            last_depth = requested_depth;
            make_bestmove(&position, position_valid, last_depth,
                          pending_move);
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
#ifndef MINI_SHOGI_TINY
        } else if (strcmp(command, "board") == 0) {
            if (position_valid)
                show_board(&position);
            fflush(stdout);
        } else if (strcmp(command, "result") == 0) {
            print_game_result(&position, position_valid, history_result);
            fflush(stdout);
        } else if (strcmp(command, "declare") == 0) {
            print_declaration_result(&position, position_valid);
            fflush(stdout);
#endif
        } else if (strcmp(command, "quit") == 0) {
            break;
        }
        /* Unrecognized commands and unsupported options are ignored. */
    }

#ifndef MINI_SHOGI_NO_HISTORY
    game_history_destroy(&history);
#endif
    return 0;
}
