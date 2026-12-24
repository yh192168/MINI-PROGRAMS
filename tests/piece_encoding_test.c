#include <stdint.h>
#include <stdio.h>
#include "shogi.h"

int main(void)
{
    unsigned int seen = 0;

    for (unsigned int side = 0; side < 2; ++side) {
        for (unsigned int kind = PAWN; kind <= DRAGON; ++kind) {
            uint8_t code = MAKE_PIECE(side, kind);
            unsigned int bit;

            if (code == EMPTY || code >= 32 ||
                PIECE_KIND(code) != kind || PIECE_SIDE(code) != side) {
                fputs("piece encoding round-trip failed\n", stderr);
                return 1;
            }
            bit = 1u << code;
            if (seen & bit) {
                fputs("piece encoding is not injective\n", stderr);
                return 1;
            }
            seen |= bit;
        }
    }

    puts("piece encoding bijection test passed.");
    return 0;
}
