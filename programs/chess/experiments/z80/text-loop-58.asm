; 58-byte terminal board editor using ZX Spectrum ROM PR-STRING.
; Board: 8 rows x 16 bytes at $9000: 8 squares, 7 spaces, CR.
; PR-STRING prints 128 bytes with BC=128; on return DE=$9080.
; Reuse D=$90 to form the target pointer in HL and source pointer in DE.
; Byte mover only: no legality, turn, initialization, or computer reply.
        org 30000
start:
        ld de,$9000
        ld bc,128
        call $203c
        ld hl,23560
        ld b,4
read_key:
        ld (hl),0
wait_key:
        ld a,(hl)
        or a
        jr z,wait_key
        push af
        djnz read_key
        ld h,d
        pop af
        sub '1'
        rlca
        rlca
        rlca
        rlca
        ld l,a
        pop af
        sub 'a'
        add a,l
        ld l,a
        pop af
        sub '1'
        rlca
        rlca
        rlca
        rlca
        ld e,a
        pop af
        sub 'a'
        add a,e
        ld e,a
        ex de,hl
        ld a,(hl)
        ld (hl),'.'
        ex de,hl
        ld (hl),a
        jr start
