#include "core.h"

static long syscall3(long n, long a, long b, long c) {
    long r;
    __asm__ volatile("syscall" : "=a"(r) : "0"(n), "D"(a), "S"(b), "d"(c) : "rcx", "r11", "memory");
    return r;
}

__attribute__((noreturn)) static void finish(long code) {
    syscall3(60, code, 0, 0);
    __builtin_unreachable();
}

__attribute__((noreturn, used)) void _start(void) {
    char input[80], output[5];
    OthelloBits x = 0, o = 0, own, other, moves;
    long n = syscall3(0, 0, (long)input, sizeof input);
    unsigned k = 0;
    char side = 0;
    if (n < 0) finish(2);
    for (long j = 0; j < n; ++j) {
        char c = input[j];
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') continue;
        if (k < 64) {
            OthelloBits b = UINT64_C(1) << k;
            if (c == 'X') x |= b;
            else if (c == 'O') o |= b;
            else if (c != '.') finish(2);
            ++k;
        } else if (!side) side = c;
    }
    if (k != 64 || (side != 'X' && side != 'O')) finish(2);
    own = side == 'X' ? x : o;
    other = side == 'X' ? o : x;
    moves = othello_legal_bits(own, other);
    if (!moves) {
        if (othello_legal_bits(other, own)) {
            output[0] = 'P'; output[1] = 'A'; output[2] = 'S'; output[3] = 'S'; output[4] = '\n';
            syscall3(1, 1, (long)output, 5);
        } else {
            output[0] = 'E'; output[1] = 'N'; output[2] = 'D'; output[3] = '\n';
            syscall3(1, 1, (long)output, 4);
        }
        finish(0);
    }
    unsigned s = (unsigned)__builtin_ctzll(moves);
    output[0] = (char)('a' + s % 8);
    output[1] = (char)('0' + 8 - s / 8);
    output[2] = '\n';
    syscall3(1, 1, (long)output, 3);
    finish(0);
}
