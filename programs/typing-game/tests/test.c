#include "../reference/typing.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    TypingResult r;
    assert(typing_evaluate("hello world","hello world",30000,&r));
    assert(r.correct==11&&r.accuracy_percent==100&&r.wpm_milli==4400);
    assert(typing_evaluate("hello","hallo!",60000,&r));
    assert(r.correct==4&&r.total==6&&r.accuracy_percent==66);
    assert(!typing_evaluate("a","a",0,&r));
    puts("Typing game tests passed");
    return 0;
}
