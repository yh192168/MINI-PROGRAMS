#include "nim.h"
unsigned nim_best_take(unsigned pile, unsigned max) {
    unsigned r;
    if (!pile || !max) return 0;
    r = pile % (max + 1u);
    return r ? r : (pile < max ? pile : max);
}
int nim_legal(unsigned pile, unsigned take, unsigned max) {
    return take >= 1 && take <= max && take <= pile;
}
