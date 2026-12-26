#include "../reference/nim.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    unsigned p;
    assert(nim_best_take(21,3)==1);
    assert(nim_best_take(20,3)==3);
    assert(nim_best_take(1,3)==1);
    assert(nim_best_take(0,3)==0);
    for(p=1;p<4;p++) assert(nim_legal(3,p,3));
    assert(!nim_legal(3,4,3));
    puts("Nim tests passed");
    return 0;
}
