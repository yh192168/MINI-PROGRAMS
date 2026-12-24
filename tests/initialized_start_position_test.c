#include <stdio.h>
#include <string.h>

/* Include the implementation so this test can inspect its private start state. */
#include "../src/tiny_binary.c"

int main(void)
{
    Position expected = {0};
    position_start(&expected);

    if (memcmp(current_position.board, expected.board,
               sizeof expected.board) != 0) {
        fputs("initialized start board differs from position_start()\n", stderr);
        return 1;
    }
    if (memcmp(current_position.hand, expected.hand,
               sizeof expected.hand) != 0) {
        fputs("initialized start hands are not empty\n", stderr);
        return 1;
    }
    if (current_position.side_to_move != expected.side_to_move) {
        fputs("initialized side to move differs from position_start()\n", stderr);
        return 1;
    }

    puts("Initialized start position matches position_start().");
    return 0;
}
