#include "http_server.h"

unsigned http_status_for_prefix(const uint8_t *prefix, unsigned length) {
    static const uint8_t get[4] = {'G', 'E', 'T', ' '};
    if (!prefix || length < 4) return 400;
    for (unsigned i = 0; i < 4; ++i)
        if (prefix[i] != get[i]) return 400;
    return 200;
}
