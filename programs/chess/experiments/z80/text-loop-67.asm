; 67-byte terminal board editor using ZX Spectrum ROM PR-STRING.
; PR-STRING at $203C prints a BC-counted sequence from DE to the active output stream.
; LAST_K at 23560 supplies input keys; board is 72 bytes at $9000.
; Each row stores eight ASCII squares plus carriage return (13).
; This remains a byte-move editor, not a legal chess program.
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
apply_move:
        ld hl,$9000
        ld l,d
        ld a,(hl)
        ld (hl),'.'
        ld l,e
        ld (hl),a
        jp start
getkey:
        ld (hl),0
waitkey:
        ld a,(hl)
        or a
        jr z,waitkey
        ret
