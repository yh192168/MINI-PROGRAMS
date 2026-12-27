; 66-byte terminal board editor using ZX Spectrum ROM PR-STRING.
; PR-STRING at $203C prints 72 bytes when BC=72 (DEC BC preserves flags).
; Board: 8 rows x 9 bytes (8 ASCII squares + carriage return).
; Reads four coordinate keys through LAST_K and moves one byte in RAM.
; JR returns to the display; no legality, turn, or computer-opponent logic.
        org 30000
start:
        ld de,$9000
        ld bc,72
        call $203c
        ld hl,23560
        call getkey
        sub 'a'
        ld d,a
        call getkey
        sub '1'
        ld c,a
        rlca
        rlca
        rlca
        add a,c
        add a,d
        ld d,a
        call getkey
        sub 'a'
        ld e,a
        call getkey
        sub '1'
        ld c,a
        rlca
        rlca
        rlca
        add a,c
        add a,e
        ld e,a
        ld hl,$9000
        ld l,d
        ld a,(hl)
        ld (hl),'.'
        ld l,e
        ld (hl),a
        jr start
getkey:
        ld (hl),0
waitkey:
        ld a,(hl)
        or a
        jr z,waitkey
        ret
