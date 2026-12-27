; 40-byte ASCII board + 2-key source/destination move loop.
; Board: 72 bytes at $9000; each rank has 8 ASCII pieces + CR.
; Empty squares are '.'; square codes are ASCII 33 + (rank*9 + file).
; Valid square codes skip the eight CR offsets. Example: e2='.', e4='@'.
; HL=LAST_K and C=-33 are initialized before display; RST 16 preserves BC,DE,HL.
; After 72 DJNZ iterations B=0; key polling reuses B to clear LAST_K.
        org 30000
start:
        ld hl,23560
        ld de,$9000
        ld bc,$48DF
display_square:
        ld a,(de)
        rst 16
        inc de
        djnz display_square
        call getkey
        add a,c
        ld d,a
        call getkey
        add a,c
        ld e,a
apply_move:
        ld h,$90
        ld l,d
        ld a,(hl)
        ld (hl),'.'
        ld l,e
        ld (hl),a
        jr start
getkey:
        ld (hl),b
waitkey:
        or (hl)
        jr z,waitkey
        ret
