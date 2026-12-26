#include "../reference/password.h"
#include <assert.h>
#include <stdio.h>

struct Source {
    unsigned value;
    int fail;
};

static int fill(void *context, uint8_t *buffer, unsigned length) {
    struct Source *source = (struct Source *)context;
    if (source->fail) return -1;
    for (unsigned i = 0; i < length; ++i) {
        source->value = source->value * 1664525u + 1013904223u;
        buffer[i] = (uint8_t)(source->value >> 24);
    }
    return 0;
}

static int allowed(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9');
}

int main(void) {
    char a[255], b[255];
    struct Source x = {1, 0}, y = {1, 0}, z = {1, 1};

    assert(password_generate(0, fill, &x, a) == -1);
    assert(password_generate(256, fill, &x, a) == -1);
    assert(password_generate(16, 0, &x, a) == -1);
    assert(password_generate(16, fill, &x, 0) == -1);
    assert(password_generate(16, fill, &z, a) == -1);
    assert(password_generate(1, fill, &x, a) == 0);
    assert(allowed(a[0]));
    assert(password_generate(255, fill, &y, b) == 0);
    for (unsigned i = 0; i < 255; ++i) assert(allowed(b[i]));
    {
        struct Source p = {123, 0}, q = {123, 0};
        assert(password_generate(64, fill, &p, a) == 0);
        assert(password_generate(64, fill, &q, b) == 0);
        for (unsigned i = 0; i < 64; ++i) assert(a[i] == b[i]);
    }
    puts("Password generator reference tests: PASS");
    return 0;
}
