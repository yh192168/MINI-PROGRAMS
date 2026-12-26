#include "../reference/music.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    assert(music_pit_divisor(440)==2711);
    assert(music_pit_divisor(880)==1355);
    assert(music_pit_divisor(0)==0);
    puts("Music PIT divisor tests passed");
    return 0;
}
