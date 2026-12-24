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

    /* Destination and final jump address are both the body base. */
    movl $0x00204000, %edi
    /* Save the eventual entry address; RET restores the original ESP. */
    pushl %edi

.Lnext_token:
    /* 0xff is reserved as EOS; 18-byte matches beyond distance 1792 are forbidden. */
    lodsb
    cmpb $0xff, %al
    je .Lbcj_start
    cmpb $0xf0, %al
    jae .Lrepeat_previous
    testb $0x80, %al
    jnz .Lback_reference

    /* Literal run: 1..128 bytes. */
    movzbl %al, %ecx
    incl %ecx
    rep movsb
    jmp .Lnext_token

.Lrepeat_previous:
    /* One-byte token: repeat the previous byte 3..17 times. */
    movzbl %al, %edx
    andl $0x0f, %edx
    addl $3, %edx
    leal -1(%edi), %eax
    xchgl %esi, %eax
    movl %edx, %ecx
    rep movsb
    xchgl %esi, %eax
    jmp .Lnext_token

.Lback_reference:
    /* Direct 11-bit distance (1..2047); far 18-byte matches are forbidden. */
    movzbl %al, %eax
    movl %eax, %edx
    andl $0x0f, %edx
    addl $3, %edx
    andl $0x70, %eax
    shll $4, %eax
    movzbl (%esi), %ecx
    incl %esi
    orl %eax, %ecx

    movl %edi, %eax
    subl %ecx, %eax
.Lcopy_back_reference:
    /* Forward REP MOVSB supports overlapping LZ references. */
    xchgl %esi, %eax
    movl %edx, %ecx
    rep movsb
    xchgl %esi, %eax
    jmp .Lnext_token

/* Restore x86 E8/E9 relative operands after decompression. */
.Lbcj_start:
    movl $0x00204000, %esi
    subl $4, %edi
.Lbcj_scan:
    cmpl %edi, %esi
    jae .Lfinished
    lodsb
    andb $0xfe, %al
    cmpb $0xe8, %al
    jne .Lbcj_scan

.Lbcj_fix:
    movl (%esi), %eax
    leal 4(%esi), %ecx
    subl %ecx, %eax
    movl %eax, (%esi)
    leal 4(%esi), %esi
    jmp .Lbcj_scan

.Lfinished:
    ret

/* The legacy packer computes payload VA = file offset + OUTER_BASE
   when __payload_return is zero. No output-end patch is needed. */
.set __payload_return, 0
.set __output_end_patch, 0
