/* Minimal Linux x86-64 integer calculator. No libc or dynamic loader. */
typedef unsigned long ulong;

static long call3(long n, long a, long b, long c) {
    register long rax __asm__("rax") = n;
    __asm__ volatile ("syscall"
        : "+a"(rax)
        : "D"(a), "S"(b), "d"(c)
        : "rcx", "r11", "memory", "cc");
    return rax;
}
static void fail(void) {
    static const char msg[] = "ERR\n";
    call3(1, 1, (long)msg, 4);
    call3(60, 1, 0, 0);
    __builtin_unreachable();
}
static char *spaces(char *p) {
    while (*p == ' ' || *p == '\t') ++p;
    return p;
}
static int number(char **p, long *v) {
    char *s = spaces(*p);
    int neg = *s == '-';
    if (neg || *s == '+') ++s;
    if (*s < '0' || *s > '9') return 0;
    ulong n = 0, lim = neg ? 2147483648UL : 2147483647UL;
    do {
        unsigned d = (unsigned)(*s - '0');
        if (n > (lim - d) / 10) return 0;
        n = n * 10 + d;
        ++s;
    } while (*s >= '0' && *s <= '9');
    *v = neg ? -(long)n : (long)n;
    *p = s;
    return 1;
}
void _start(void) {
    char in[64], out[24];
    long n = call3(0, 0, (long)in, sizeof in - 1);
    if (n <= 0 || n >= (long)sizeof in) fail();
    in[n] = 0;
    char *p = in;
    long a, b, r;
    if (!number(&p, &a)) fail();
    p = spaces(p);
    char op = *p++;
    if (op != '+' && op != '-' && op != '*' && op != '/') fail();
    if (!number(&p, &b)) fail();
    p = spaces(p);
    if (*p && *p != '\n' && *p != '\r') fail();
    if (op == '+') r = a + b;
    else if (op == '-') r = a - b;
    else if (op == '*') r = a * b;
    else {
        if (!b) fail();
        r = a / b;
    }
    char *q = out + 24;
    *--q = '\n';
    ulong mag = r < 0 ? 0UL - (ulong)r : (ulong)r;
    do { *--q = (char)('0' + mag % 10); mag /= 10; } while (mag);
    if (r < 0) *--q = '-';
    call3(1, 1, (long)q, (long)(out + 24 - q));
    call3(60, 0, 0, 0);
    __builtin_unreachable();
}
