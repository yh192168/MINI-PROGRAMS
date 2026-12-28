static unsigned short dos21(unsigned short ax, unsigned short bx,
                            unsigned short cx, void *dx)
{
    unsigned short flags;
    __asm__ volatile("int $0x21\n\tpushf\n\tpopw %0"
                     : "=m"(flags), "+a"(ax)
                     : "b"(bx), "c"(cx), "d"(dx)
                     : "cc", "memory");
    return (flags & 1) ? 0xffffu : ax;
}

void dos16_c_smoke(void)
{
    static const char filename[] = "CSMOKE.TXT";
    static const char message[] = "IA16 C ENTRY OK";
    unsigned short handle;
    handle = dos21(0x3c00u, 0, 0, (void *)filename);
    if (handle == 0xffffu) return;
    dos21(0x4000u, handle, sizeof(message) - 1, (void *)message);
    dos21(0x3e00u, handle, 0, 0);
}
