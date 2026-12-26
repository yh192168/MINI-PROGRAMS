bits 16
cpu 386
org 100h

start:
    push cs
    pop ds
    cld
    mov dx, input_buffer
    mov ah, 0Ah
    int 21h

    mov si, input_buffer + 2
    call parse_number
    jc error
    mov [operand_a], eax

.skip_operator:
    mov al, [si]
    cmp al, ' '
    je .skip_operator_next
    cmp al, 9
    jne .operator
.skip_operator_next:
    inc si
    jmp .skip_operator

.operator:
    mov [operator], al
    inc si
    cmp al, '+'
    je .rhs
    cmp al, '-'
    je .rhs
    cmp al, '*'
    je .rhs
    cmp al, '/'
    jne error

.rhs:
    call parse_number
    jc error
    mov [operand_b], eax

.skip_end:
    mov al, [si]
    cmp al, ' '
    je .skip_end_next
    cmp al, 9
    jne .check_end
.skip_end_next:
    inc si
    jmp .skip_end

.check_end:
    cmp al, 13
    je .calculate
    test al, al
    jnz error

.calculate:
    mov eax, [operand_a]
    mov ebx, [operand_b]
    cmp byte [operator], '+'
    je .add
    cmp byte [operator], '-'
    je .subtract
    cmp byte [operator], '*'
    je .multiply

    test ebx, ebx
    jz error
    cmp eax, 80000000h
    jne .divide
    cmp ebx, -1
    jne .divide
    mov eax, 80000000h
    xor edx, edx
    jmp .format
.divide:
    cdq
    idiv ebx
    cdq
    jmp .format

.add:
    cdq
    mov ecx, ebx
    sar ecx, 31
    add eax, ebx
    adc edx, ecx
    jmp .format

.subtract:
    cdq
    mov ecx, ebx
    sar ecx, 31
    sub eax, ebx
    sbb edx, ecx
    jmp .format

.multiply:
    imul ebx

.format:
    xor ebp, ebp
    test edx, edx
    jns .magnitude
    inc bp
    neg eax
    adc edx, 0
    neg edx
.magnitude:
    mov di, output_buffer + 20
    mov byte [di], 13
    mov byte [di + 1], 10
    mov byte [di + 2], '$'
    mov ebx, 10
.convert:
    push eax
    mov eax, edx
    xor edx, edx
    div ebx
    mov ecx, eax
    pop eax
    div ebx
    dec di
    add dl, '0'
    mov [di], dl
    mov edx, ecx
    push eax
    or eax, edx
    pop eax
    jnz .convert
    test bp, bp
    jz .print
    dec di
    mov byte [di], '-'
.print:
    mov dx, di
    mov ah, 09h
    int 21h
    mov ax, 4C00h
    int 21h

error:
    mov dx, error_message
    mov ah, 09h
    int 21h
    mov ax, 4C01h
    int 21h

; SI points to a signed decimal token. Returns EAX and CF status.
; BP=7 for positive values, BP=8 for negative values.
parse_number:
.skip_space:
    mov al, [si]
    cmp al, ' '
    je .space
    cmp al, 9
    jne .sign
.space:
    inc si
    jmp .skip_space

.sign:
    mov bp, 7
    cmp al, '-'
    jne .plus
    inc bp
    inc si
    jmp .digits
.plus:
    cmp al, '+'
    jne .digits
    inc si

.digits:
    xor eax, eax
    xor cx, cx
.loop:
    xor edx, edx
    mov dl, [si]
    sub dl, '0'
    cmp dl, 9
    ja .end_digits
    cmp eax, 214748364
    ja .bad
    jb .accumulate
    cmp dx, bp
    ja .bad
.accumulate:
    imul eax, eax, 10
    add eax, edx
    inc si
    inc cx
    jmp .loop

.end_digits:
    test cx, cx
    jz .bad
    cmp bp, 8
    jne .good
    neg eax
.good:
    clc
    ret
.bad:
    stc
    ret

operator: db 0
operand_a: dd 0
operand_b: dd 0
input_buffer: db 64, 0, 65 dup (0)
output_buffer: times 23 db 0
error_message: db 'ERR', 13, 10, '$'
