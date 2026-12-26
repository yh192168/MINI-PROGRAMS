#include "password.h"

int password_generate(unsigned length, PasswordRandomFill fill,
                      void *context, char *output) {
    static const char alphabet[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    uint8_t random[32];
    unsigned written = 0;

    if (!length || length > 255u || !fill || !output) return -1;
    while (written < length) {
        if (fill(context, random, sizeof random)) return -1;
        for (unsigned i = 0; i < sizeof random && written < length; ++i) {
            unsigned value = random[i];
            if (value < 248u)
                output[written++] = alphabet[value % 62u];
        }
    }
    return 0;
}
