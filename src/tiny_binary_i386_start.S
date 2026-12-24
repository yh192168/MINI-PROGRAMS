    .text
    .globl _start
    .type _start, @function
_start:
    call tiny_binary_main
#ifdef MINI_SHOGI_I386_TINY_START_BYTE
    /* tiny_binary_main returns exactly 0 or 1, so EAX's upper bytes are zero. */
    xchgl %eax, %ebx
    movb $1, %al
#elif defined(MINI_SHOGI_I386_TINY_START)
    xchgl %eax, %ebx
    pushl $1
    popl %eax
#else
    movl %eax, %ebx
    movl $1, %eax
#endif
    int $0x80
    .size _start, .-_start

    .section .note.GNU-stack,"",@progbits
