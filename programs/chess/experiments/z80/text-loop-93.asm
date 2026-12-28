; 93-byte self-initializing 64-square flat-board editor.
; The board is a linear 64-byte array at $9000, not an 8x8 rendered grid.
; Empty squares are '.', input key = ASCII 33 + linear square index.
; Program initializes the standard chess starting position itself.
; Spectrum ROM dependencies: LAST_K at 23560, PRINT-A via RST 16.
        org 30000

init:
        ld hl,$9000
        ld b,64
fill_empty:
        ld (hl),'.'
        inc hl
        djnz fill_empty

        ld hl,pieces
        ld de,$9000
        ld bc,16
        ldir

        ld hl,pieces
        ld de,$9030
        ld b,16
black_pieces:
        ld a,(hl)
        xor $20
        ld (de),a
        inc hl
        inc de
        djnz black_pieces

start:
        ld hl,23560
        ld de,$9000
        ld bc,$40DF
display:
        ld a,(de)
        rst 16
        inc de
        djnz display

        call getkey
        add a,c
        ld d,a
        call getkey
        add a,c
        ld e,a

move:
        ld h,$90
        ld l,d
        ld a,(hl)
        ld (hl),'.'
        ld l,e
        ld (hl),a
        jr start

getkey:
        xor a
        ld (hl),a
waitkey:
        or (hl)
        jr z,waitkey
        ret

pieces:
        db "RNBQKBNRPPPPPPPP"
