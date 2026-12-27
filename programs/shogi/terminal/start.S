.text
.globl _start
.type _start,@function
_start:
    call tiny_terminal_main
    movl %eax, %edi
    pushq $60
    popq %rax
    syscall
.size _start, .-_start
.section .note.GNU-stack,"",@progbits
