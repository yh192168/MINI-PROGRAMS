; 133-byte self-initializing terminal board editor.
; Creates a standard 128-byte 16-stride ASCII board at $9000 at startup.
; EXX lets one source row populate both back ranks; XOR $20 changes case.
; Each rank has 8 squares, 7 spaces, CR. PR-STRING displays all 128 bytes.
; Four coordinate keys are read through LAST_K; a raw byte is moved.
; No chess legality, side-to-move, or computer opponent.
        org 30000
start:
        ld hl,$9000
        ld (hl),' '
        ld de,$9001
        ld bc,127
        ldir
        ld hl,$900f
        ld de,16
        ld b,8
cr_loop:
        ld (hl),13
        add hl,de
        djnz cr_loop
        ld hl,backrow
        ld de,$9000
        ld b,8
        exx
        ld de,$9070
        exx
backcopy:
        ld a,(hl)
        ld (de),a
        xor $20
        exx
        ld (de),a
        inc de
        exx
        inc hl
        inc de
        djnz backcopy
        ld hl,$9010
        ld de,$9060
        ld b,8
        ld a,'p'
pawns:
        ld (hl),'P'
        ld (de),a
        inc hl
        inc de
        djnz pawns
display:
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
        ld e,a
        pop af
        sub 'a'
        add a,e
        ld e,a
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
        ld a,(hl)
        ld (hl),'.'
        ex de,hl
        ld (hl),a
        jr display
backrow:
        db 'R','N','B','Q','K','B','N','R'
