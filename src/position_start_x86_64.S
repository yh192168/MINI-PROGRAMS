/* Compact start-position initializer for the Linux x86-64 size profile.
 * ABI: System V; RDI points to Position.
 * Build contract: MINI_SHOGI_NO_MOVE_NUMBER (Position is exactly 96 bytes).
 */
.text
.globl position_start
.type position_start,@function
position_start:
    movq %rdi, %r8
    xorl %eax, %eax
    movl $96, %ecx
    rep stosb

    leaq white_back_rank(%rip), %rsi
    movq %r8, %rdi
    movl $9, %ecx
    rep movsb

    leaq white_back_rank(%rip), %rsi
    leaq 72(%r8), %rdi
    movl $9, %ecx
.Lblack_back_rank:
    lodsb
    xorb $16, %al
    stosb
    loop .Lblack_back_rank

    movb $23, 10(%r8)       /* White rook */
    movb $22, 16(%r8)       /* White bishop */
    movb $6, 64(%r8)        /* Black bishop */
    movb $7, 70(%r8)        /* Black rook */

    movb $17, %al
    leaq 18(%r8), %rdi
    movl $9, %ecx
    rep stosb               /* White pawns */

    movb $1, %al
    leaq 54(%r8), %rdi
    movl $9, %ecx
    rep stosb               /* Black pawns */

    ret
.size position_start, .-position_start

.section .rodata
white_back_rank:
    .byte 18,19,20,21,24,21,20,19,18

.section .note.GNU-stack,"",@progbits
