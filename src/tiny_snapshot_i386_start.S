    .text
    .globl _start
    .type _start, @function
_start:
    call tiny_snapshot_main
    movl %eax, %ebx
    movl $1, %eax
    int $0x80
    .size _start, .-_start

    .section .note.GNU-stack,"",@progbits
