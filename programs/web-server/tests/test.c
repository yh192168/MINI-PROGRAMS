#include "../reference/http_server.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    static const uint8_t get[] = {'G','E','T',' '};
    static const uint8_t post[] = {'P','O','S','T'};
    static const uint8_t short_get[] = {'G','E','T'};
    assert(http_status_for_prefix(get, sizeof get) == 200);
    assert(http_status_for_prefix(post, sizeof post) == 400);
    assert(http_status_for_prefix(short_get, sizeof short_get) == 400);
    assert(http_status_for_prefix(0, 4) == 400);
    assert(http_status_for_prefix(get, 0) == 400);
    puts("Tiny HTTP server reference tests: PASS");
    return 0;
}
