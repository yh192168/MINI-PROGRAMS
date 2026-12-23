#include "shogi.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    Position p;
    _Static_assert(sizeof p.board == 52,
                   "81 five-bit squares require a 52-byte padded buffer");

    memset(&p, 0, sizeof(p));
    for (unsigned int square = 0; square < SHOGI_SQUARES; ++square) {
        uint8_t piece = (uint8_t)((square * 11u + 7u) & 31u);
        BOARD_SET(&p, square, piece);
    }

    for (unsigned int square = 0; square < SHOGI_SQUARES; ++square) {
        uint8_t expected = (uint8_t)((square * 11u + 7u) & 31u);
        uint8_t actual = BOARD_GET(&p, square);
        if (actual != expected) {
            fprintf(stderr, "packed board mismatch at %u: %u != %u\n",
                    square, actual, expected);
            return 1;
        }
    }

    /* Overwrite squares in reverse order to exercise shared-byte updates. */
    for (int square = SHOGI_SQUARES - 1; square >= 0; --square)
        BOARD_SET(&p, (unsigned int)square,
                  (uint8_t)((30 - square) & 31));

    for (unsigned int square = 0; square < SHOGI_SQUARES; ++square) {
        uint8_t expected = (uint8_t)((30 - (int)square) & 31);
        if (BOARD_GET(&p, square) != expected) {
            fprintf(stderr, "packed board overlap mismatch at %u\n", square);
            return 1;
        }
    }

    puts("5-bit packed board test passed: 81 squares round-trip without overlap.");
    return 0;
}
