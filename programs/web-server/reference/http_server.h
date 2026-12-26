#ifndef MINI_PROGRAMS_HTTP_SERVER_H
#define MINI_PROGRAMS_HTTP_SERVER_H
#include <stdint.h>

/* The tiny server's deliberately narrow request contract: "GET " prefix only. */
unsigned http_status_for_prefix(const uint8_t *prefix, unsigned length);
#endif
