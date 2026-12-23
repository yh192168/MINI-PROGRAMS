#include <stdio.h>
#include "shogi.h"

static char piece_char(uint8_t piece)
{
    static const char names[] = "?PLNSGBRK+ p l n s g b r k";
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
    case PRO_PAWN: c = '+'; break;
    case PRO_LANCE: c = '+'; break;
    case PRO_KNIGHT: c = '+'; break;
    case PRO_SILVER: c = '+'; break;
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
        for (int file = 8; file >= 0; --file) {
            uint8_t piece = p->board[rank * 9 + file];
            printf("%c ", piece_char(piece));
        }
        putchar('\n');
    }
    printf("side to move: %s\n", p->side_to_move ? "White" : "Black");
}

int main(void)
{
    Position position;
    char command[32];

    position_start(&position);
    puts("MINI-SHOGI reference engine (development build)");
    puts("Commands: board, quit");

    while (printf("> "), fflush(stdout),
           scanf("%31s", command) == 1) {
        if (command[0] == 'q')
            break;
        if (command[0] == 'b')
            show_board(&position);
        else
            puts("Unknown command.");
    }
    return 0;
}
