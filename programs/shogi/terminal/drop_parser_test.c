#define MINI_SHOGI_PASS_INPUT_LENGTH 1
#define MINI_SHOGI_REUSE_GLYPH_NAMES 1
#define MINI_SHOGI_DROP_PTR_SCAN 1
#include "tiny_terminal.c"

int main(void)
{
    static const char tokens[SHOGI_HAND_TYPES][5] = {
        "P*5e", "L*5e", "N*5e", "S*5e", "G*5e", "B*5e", "R*5e"
    };

    for (int kind = PAWN; kind <= ROOK; ++kind) {
        position_start(&game);
        game.board[6 * 9 + 4] = EMPTY;
        game.hand[0][kind - PAWN] = 1;

        if (!apply_human(tokens[kind - PAWN], 4))
            return 1;
        if (game.board[40] != MAKE_PIECE(0, kind))
            return 2;
        if (game.hand[0][kind - PAWN] != 0)
            return 3;
        if (game.side_to_move != 1)
            return 4;
    }

    position_start(&game);
    game.hand[0][LANCE - PAWN] = 1;
    if (apply_human("X*5e", 4))
        return 5;
    if (apply_human("L*0e", 4))
        return 6;
    return 0;
}
