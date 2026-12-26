#include "../reference/life.h"
#include <assert.h>
#include <stdio.h>
static void equal(const LifeGrid *a, const LifeGrid *b) {
    for (unsigned y = 0; y < 8; ++y) assert(a->rows[y] == b->rows[y]);
}
int main(void) {
    LifeGrid a = {{0}}, b = {{0}}, expected = {{0}};
    assert(life_step(0, &b) == -1);
    assert(life_step(&a, 0) == -1);
    assert(life_run(0, 1, &b) == -1);
    assert(life_run(&a, 1, 0) == -1);
    assert(life_run(&a, 255, &b) == 0);
    equal(&a, &b);
    a.rows[3] = a.rows[4] = 0x18;
    assert(life_step(&a, &b) == 0);
    equal(&a, &b);
    a = (LifeGrid){{0}};
    a.rows[4] = 0x38;
    expected = (LifeGrid){{0}};
    expected.rows[3] = expected.rows[4] = expected.rows[5] = 0x10;
    assert(life_run(&a, 1, &b) == 0);
    equal(&b, &expected);
    assert(life_run(&a, 2, &b) == 0);
    equal(&a, &b);
    a = (LifeGrid){{0}};
    a.rows[0] = 0x03;
    a.rows[1] = 0x01;
    expected = (LifeGrid){{0}};
    expected.rows[0] = expected.rows[1] = 0x03;
    assert(life_step(&a, &b) == 0);
    equal(&b, &expected);
    assert(life_step(&a, &a) == 0);
    equal(&a, &expected);
    assert(life_run(&a, 0, &a) == 0);
    equal(&a, &expected);
    puts("Conway's Life reference tests: PASS");
    return 0;
}
