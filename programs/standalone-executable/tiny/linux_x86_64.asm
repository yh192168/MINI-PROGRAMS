BITS 64
ORG 0x400000

elf_header:
    db 0x7f, "ELF"
    db 2, 1, 1, 0
    times 8 db 0
    dw 2
    dw 62
    dd 1
    dq _start
    dq program_header - $$
    dq 0
    dd 0
    dw 64
    dw 56
    dw 1
    dw 64
    dw 0
    dw 0

program_header:
    dd 1
    dd 5
    dq 0
    dq 0x400000
    dq 0x400000
    dq file_end - $$
    dq file_end - $$
    dq 0x1000

_start:
    push byte 1
    pop rax
    push byte 1
    pop rdi
    lea rsi, [rel message]
    push byte 1
    pop rdx
    syscall

    mov al, 60
    xor edi, edi
    syscall

message:
    db 'Y'

file_end:
