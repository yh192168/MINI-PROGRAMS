#include "shogi.h"

#include <stdio.h>
#include <string.h>

static Position actual;

int main(void)
{
    Position expected;
    Move actual_moves[SHOGI_MAX_MOVES];
    Move expected_moves[SHOGI_MAX_MOVES];
    static const char initial_sfen[] =
        "lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL b - 1";

    memset(&expected, 0, sizeof(expected));
    position_start(&actual);
    if (!position_from_sfen(&expected, initial_sfen)) {
        fputs("failed to parse reference starting SFEN\\n", stderr);
        return 1;
    }

    if (memcmp(actual.board, expected.board, sizeof(actual.board)) != 0) {
        fputs("static start board differs from standard SFEN board\\n", stderr);
        for (int row = 0; row < 9; ++row) {
            for (int file = 0; file < 9; ++file) {
                int sq = row * 9 + file;
                if (actual.board[sq] != expected.board[sq]) {
                    fprintf(stderr, "square %d: %u != %u\\n",
                            sq, actual.board[sq], expected.board[sq]);
                    return 1;
                }
            }
        }
        return 1;
    }
    if (memcmp(actual.hand, expected.hand, sizeof(actual.hand)) != 0 ||
        actual.side_to_move != expected.side_to_move) {
        fputs("static start hand or side-to-move differs from SFEN\\n", stderr);
        return 1;
    }

    int actual_count = generate_pseudo_legal(&actual, actual_moves,
                                              SHOGI_MAX_MOVES);
    int expected_count = generate_pseudo_legal(&expected, expected_moves,
                                                SHOGI_MAX_MOVES);
    if (actual_count != expected_count || actual_count < 0) {
        fprintf(stderr, "legal candidate count mismatch: %d != %d\\n",
                actual_count, expected_count);
        return 1;
    }
    for (int i = 0; i < actual_count; ++i) {
        if (actual_moves[i].from != expected_moves[i].from ||
            actual_moves[i].to != expected_moves[i].to) {
            fprintf(stderr, "generated move differs at index %d\\n", i);
            return 1;
        }
    }

    puts("Static start board test passed: matches standard SFEN and move generation.");
    return 0;
}
