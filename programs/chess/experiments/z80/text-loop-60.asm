; 60-byte terminal board editor using ZX Spectrum ROM PR-STRING.
; Board: 8 rows x 16 bytes at $9000: 8 squares, 7 spaces, CR.
; 16-byte stride makes rank*16 a four-bit rotate with no correction add.
; PR-STRING prints 128 bytes with BC=129 because it decrements before output.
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
        pop af
        sub '1'
        rlca
        rlca
        rlca
        rlca
        ld d,a
        pop af
        sub 'a'
        add a,d
        ld e,a
        pop af
        sub '1'
        rlca
        rlca
        rlca
        rlca
        ld d,a
        pop af
        sub 'a'
        add a,d
        ld d,a
        ld hl,$9000
        ld l,d
        ld a,(hl)
        ld (hl),'.'
        ld l,e
        ld (hl),a
        jr start
