#include "../reference/http_server.h"

static inline __attribute__((always_inline)) long syscall3(
    long number, long first, long second, long third) {
    long result;
    __asm__ volatile ("syscall" : "=a"(result)
        : "a"(number), "D"(first), "S"(second), "d"(third)
        : "rcx", "r11", "memory");
    return result;
}

static long write_all(long fd, const char *data, unsigned length) {
    unsigned sent = 0;
    while (sent < length) {
        long n = syscall3(1, fd, (long)(data + sent), length - sent);
        if (n <= 0) return -1;
        sent += (unsigned)n;
    }
    return (long)sent;
}

static __attribute__((noreturn)) void exit_now(unsigned status) {
    (void)syscall3(60, (long)status, 0, 0);
    __builtin_unreachable();
}

__attribute__((noreturn)) void _start(void) {
    static const char ok[] =
        "HTTP/1.0 200 OK\r\nContent-Length: 13\r\n"
        "Content-Type: text/plain\r\nConnection: close\r\n\r\n"
        "Hello, world!";
    static const char bad[] =
        "HTTP/1.0 400 Bad Request\r\nContent-Length: 0\r\n"
        "Connection: close\r\n\r\n";
    uint8_t address[16] = {2, 0, 0, 0, 127, 0, 0, 1};
    uint32_t address_length = sizeof address;
    uint8_t request[128];
    unsigned received = 0;
    int complete = 0;
    long server = syscall3(41, 2, 1, 0);

    if (server < 0) exit_now(1);
    if (syscall3(49, server, (long)address, sizeof address) < 0)
        exit_now(1);
    if (syscall3(50, server, 1, 0) < 0) exit_now(1);
    if (syscall3(51, server, (long)address, (long)&address_length) < 0)
        exit_now(1);
    if (write_all(1, (const char *)(address + 2), 2) != 2)
        exit_now(1);

    long client = syscall3(43, server, 0, 0);
    if (client < 0) exit_now(1);
    while (received < sizeof request) {
        unsigned previous = received;
        long n = syscall3(0, client, (long)(request + received),
                          sizeof request - received);
        if (n <= 0) break;
        received += (unsigned)n;
        for (unsigned i = previous > 3 ? previous - 3 : 0;
             i + 4 <= received; ++i) {
            if (request[i] == '\r' && request[i + 1] == '\n' &&
                request[i + 2] == '\r' && request[i + 3] == '\n') {
                complete = 1;
                break;
            }
        }
        if (complete) break;
    }

    unsigned status = complete ? http_status_for_prefix(request, received) : 400;
    if (status == 200)
        (void)write_all(client, ok, sizeof ok - 1);
    else
        (void)write_all(client, bad, sizeof bad - 1);

    (void)syscall3(3, client, 0, 0);
    (void)syscall3(3, server, 0, 0);
    exit_now(0);
}
