#include "tiny_terminal.c"

/* Exercise the terminal formatter for every reachable per-kind hand count
   from zero through the standard-start material maximum (18 pawns). */
int main(void)
{
    for (unsigned count = 0; count <= 18; ++count) {
        for (int kind = 0; kind < SHOGI_HAND_TYPES; ++kind)
            game.hand[0][kind] = 0;
        game.hand[0][0] = (uint8_t)count;
        hand(0);
    }
    return 0;
}
