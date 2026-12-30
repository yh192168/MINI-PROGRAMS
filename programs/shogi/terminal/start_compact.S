.text
.globl _start
.type _start,@function
_start:
    /* Linux x86-64 enters an ELF process with RSP 16-byte aligned. */
    call tiny_terminal_main
    movl %eax, %edi
    /* tiny_terminal_main returns 0, so RAX is zero before setting AL=60. */
    movb $60, %al
    syscall
    hlt
.size _start, .-_start

.section .note.GNU-stack,"",@progbits
