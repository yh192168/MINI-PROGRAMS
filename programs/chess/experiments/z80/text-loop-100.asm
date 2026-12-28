; Exactly 100-byte self-initializing 8x8 ASCII board editor.
; Board: 64 bytes at $9000, linear a1=0..h8=63; empty='.'.
; Initial position is generated in the image; no external board preload.
; Square key = ASCII 33 + linear square index. Two keys move one byte.
; Spectrum ROM dependencies: LAST_K at 23560, PRINT-A via RST 16.
; Displays eight rows of eight squares and applies a source/destination move.
        org 30000

init:
        ld hl,$9000
        ld b,64
fill_empty:
        ld (hl),'.'
        inc hl
        djnz fill_empty

        ld hl,pieces
        push hl
        ld de,$9000
        ld bc,16
        ldir
        pop hl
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
        ld a,e
        and 7
        jr nz,no_newline
        ld a,13
        rst 16
no_newline:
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
