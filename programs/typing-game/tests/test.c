#include "../reference/typing.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    static const char exact[] = TYPING_TARGET;
    static const char lower[] = "small code builds fast";
    static const char short_input[] = "SMALL";

    assert(typing_correct(exact, TYPING_TARGET_LENGTH) == 22);
    assert(typing_correct(lower, TYPING_TARGET_LENGTH) == 3);
    assert(typing_correct(short_input, 5) == 5);
    assert(typing_correct(exact, TYPING_TARGET_LENGTH + 4) == 22);
    assert(typing_correct(0, 22) == 0);
    assert(typing_accuracy(22, 22) == 100);
    assert(typing_accuracy(21, 22) == 95);
    assert(typing_accuracy(0, 22) == 0);
    assert(typing_accuracy(1, 0) == 0);
    assert(typing_accuracy(99, 22) == 100);
    assert(typing_wpm(22, 60000) == 4);
    assert(typing_wpm(0, 1000) == 0);
    assert(typing_wpm(22, 0) == 0);
    puts("Typing game reference tests: PASS");
    return 0;
}
