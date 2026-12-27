; 62-byte terminal board editor using ZX Spectrum ROM PR-STRING.
; Board: 8 rows x 9 bytes (8 ASCII squares + CR) at $9000.
; Four keyboard bytes are temporarily stacked, then mapped to 9-stride squares.
; PR-STRING at $203C prints exactly BC bytes; this 72-byte buffer uses BC=72.
; Byte mover only: no legality, turn, initialization, or computer reply.
        org 30000
start:
        ld de,$9000
        ld bc,72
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
        ld c,a
        rlca
        rlca
        rlca
        add a,c
        ld d,a
        pop af
        sub 'a'
        add a,d
        ld e,a
        pop af
        sub '1'
        ld c,a
        rlca
        rlca
        rlca
        add a,c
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
