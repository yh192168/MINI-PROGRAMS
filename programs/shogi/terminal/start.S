.text
.globl _start
.type _start,@function
_start:
    call tiny_terminal_main
    movl %eax, %edi
    movq $60, %rax
    syscall
    hlt
.size _start, .-_start
.section .note.GNU-stack,"",@progbits
