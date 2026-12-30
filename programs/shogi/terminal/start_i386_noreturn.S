.text
.globl _start
.type _start,@function
_start:
    call tiny_terminal_main
    movl %eax, %ebx
    movb $1, %al
    int $0x80
    /* Linux SYS_exit does not return. */
.size _start, .-_start

.section .note.GNU-stack,"",@progbits
