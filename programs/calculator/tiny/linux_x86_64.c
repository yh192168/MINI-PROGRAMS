/* Minimal Linux x86-64 integer calculator. No libc or dynamic loader. */
typedef unsigned long ulong;

static long call3(long n, long a, long b, long c) {
    register long rax __asm__("rax") = n;
    __asm__ volatile ("syscall"
        : "+a"(rax)
        : "D"(a), "S"(b), "d"(c)
        : "rcx", "r11", "memory");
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
static int output(long v, char *out) {
    char *p = out + sizeof out;
    ulong n = v < 0 ? 0UL - (ulong)v : (ulong)v;
    do { *--p = (char)('0' + n % 10); n /= 10; } while (n);
    if (v < 0) *--p = '-';
    {
        char *start = p;
        int len = (int)(out + sizeof out - start);
        for (int i = 0; i < len; ++i) out[i] = start[i];
        out[len] = '\n';
        return len + 1;
    }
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
    int len = output(r, out);
    call3(1, 1, (long)out, len);
    call3(60, 0, 0, 0);
    __builtin_unreachable();
}
