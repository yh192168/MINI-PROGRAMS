bits 64
default rel
global _start

section .text
_start:
    sub rsp, 128
    xor eax, eax
    xor edi, edi
    mov rsi, rsp
    mov edx, 63
    syscall
    test rax, rax
    jle .error
    mov byte [rsp + rax], 0

    mov rsi, rsp
    call parse_number
    jc .error
    mov r12, rax

.skip_operator_space:
    mov al, [rsi]
    cmp al, ' '
    je .skip_operator_next
    cmp al, 9
    jne .operator
.skip_operator_next:
    inc rsi
    jmp .skip_operator_space

.operator:
    movzx r14d, byte [rsi]
    inc rsi
    cmp r14d, '+'
    je .parse_rhs
    cmp r14d, '-'
    je .parse_rhs
    cmp r14d, '*'
    je .parse_rhs
    cmp r14d, '/'
    jne .error

.parse_rhs:
    call parse_number
    jc .error
    mov r13, rax

.skip_end_space:
    mov al, [rsi]
    cmp al, ' '
    je .skip_end_next
    cmp al, 9
    jne .check_end
.skip_end_next:
    inc rsi
    jmp .skip_end_space

.check_end:
    test al, al
    jz .calculate
    cmp al, 10
    je .calculate
    cmp al, 13
    jne .error

.calculate:
    mov rax, r12
    cmp r14d, '+'
    je .add
    cmp r14d, '-'
    je .subtract
    cmp r14d, '*'
    je .multiply
    test r13, r13
    jz .error
    cqo
    idiv r13
    jmp .format

.add:
    add rax, r13
    jmp .format
.subtract:
    sub rax, r13
    jmp .format
.multiply:
    imul rax, r13

.format:
    xor r15d, r15d
    test rax, rax
    jns .magnitude
    mov r15d, 1
    neg rax
.magnitude:
    lea rdi, [rsp + 127]
    mov byte [rdi], 10
    mov ebx, 10
.convert:
    dec rdi
    xor edx, edx
    div rbx
    add dl, '0'
    mov [rdi], dl
    test rax, rax
    jnz .convert
    test r15d, r15d
    jz .write_result
    dec rdi
    mov byte [rdi], '-'

.write_result:
    mov rsi, rdi
    lea rdx, [rsp + 128]
    sub rdx, rsi
    mov eax, 1
    mov edi, 1
    syscall
    xor edi, edi
    mov eax, 60
    syscall

.error:
    mov eax, 1
    mov edi, 1
    lea rsi, [rel error_message]
    mov edx, 4
    syscall
    mov eax, 60
    mov edi, 1
    syscall

; RSI points to the first character. Returns signed 64-bit RAX and advances
; RSI; CF=1 means a missing or out-of-range signed 32-bit operand.
parse_number:
.skip_space:
    mov al, [rsi]
    cmp al, ' '
    je .space
    cmp al, 9
    jne .sign
.space:
    inc rsi
    jmp .skip_space

.sign:
    xor r8d, r8d
    cmp al, '-'
    jne .plus
    mov r8d, 1
    inc rsi
    jmp .digits
.plus:
    cmp al, '+'
    jne .digits
    inc rsi

.digits:
    xor eax, eax
    xor r9d, r9d
.loop:
    movzx edx, byte [rsi]
    sub edx, '0'
    cmp edx, 9
    ja .end_digits
    cmp eax, 214748364
    ja .bad
    jb .accumulate
    test r8d, r8d
    jnz .negative_limit
    cmp edx, 7
    ja .bad
    jmp .accumulate
.negative_limit:
    cmp edx, 8
    ja .bad
.accumulate:
    lea eax, [rax + rax*4]
    lea eax, [rdx + rax*2]
    inc rsi
    inc r9d
    jmp .loop

.end_digits:
    test r9d, r9d
    jz .bad
    test r8d, r8d
    jz .good
    neg rax
.good:
    clc
    ret
.bad:
    stc
    ret

section .rodata
error_message: db 'ERR', 10

section .note.GNU-stack noalloc noexec nowrite progbits
