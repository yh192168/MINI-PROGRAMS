.section .text.start,"ax",@progbits
.globl _start
.globl __payload_return
.globl __payload_delta_patch
.globl __output_end_patch

_start:
    /* Patched absolute address of the compressed payload. */
    .byte 0xbe
__payload_delta_patch:
    .long 0

    movl $0x00204000, %edi
    pushl %edi

.Lnext_token:
    /* The compressor reserves 0xff as the stream terminator. */
    lodsb
    cmpb $0xff, %al
    je .Lbcj_start
    testb $0x80, %al
    jnz .Lback_reference

    movzbl %al, %ecx
    incl %ecx
    rep movsb
    jmp .Lnext_token

.Lback_reference:
    /* 11-bit distance (1..2048); 0xff is excluded by the compressor. */
    movzbl %al, %eax
    movl %eax, %edx
    andl $0x0f, %edx
    addl $3, %edx
    andl $0x70, %eax
    shll $4, %eax
    movzbl (%esi), %ecx
    incl %esi
    orl %eax, %ecx
    incl %ecx

    movl %edi, %eax
    subl %ecx, %eax
.Lcopy_back_reference:
    xchgl %esi, %eax
    movl %edx, %ecx
    rep movsb
    xchgl %esi, %eax
    jmp .Lnext_token

/* Restore CALL/JMP and near Jcc rel32 operands after decompression. */
.Lbcj_start:
    movl $0x00204000, %esi
    subl $4, %edi
.Lbcj_scan:
    cmpl %edi, %esi
    jae .Lfinished
    lodsb
    cmpb $0xe8, %al
    je .Lbcj_fix
    cmpb $0xe9, %al
    je .Lbcj_fix
    cmpb $0x0f, %al
    jne .Lbcj_scan
    /* A two-byte opcode needs four complete displacement bytes after it. */
    cmpl %edi, %esi
    jae .Lbcj_scan
    lodsb
    cmpb $0x80, %al
    jb .Lbcj_scan
    cmpb $0x90, %al
    jae .Lbcj_scan

.Lbcj_fix:
    movl (%esi), %eax
    leal 4(%esi), %ecx
    subl %ecx, %eax
    movl %eax, (%esi)
    leal 4(%esi), %esi
    jmp .Lbcj_scan

.Lfinished:
    ret

.set __payload_return, 0
.set __output_end_patch, 0
