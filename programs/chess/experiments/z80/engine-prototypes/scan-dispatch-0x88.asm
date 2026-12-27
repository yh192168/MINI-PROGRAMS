; 0x88 board scanner/dispatcher integration prototype.
; Entry: IXH=side bit (white 0 / black 2), DE=output buffer.
; Board page is $7F00; B scans the 64 valid 0x88 squares.
; It emits [source, destinations..., $88] for each piece of the requested side.
; External position-independent modules are loaded at fixed pages:
; pawn $7600, slider $7700, shared leaper $7800.
; This is pseudo-legal candidate enumeration, not a complete game.
        org 30000
scan_entry:
        ld b,0
scan_square:
        ld a,b
        and $88
        jr nz,row_skip
        ld h,$7f
        ld l,b
        ld a,(hl)
        or a
        jr z,next_square
        and 2
        db $dd,$bc
        jr nz,next_square
        ld a,b
        ld (de),a
        inc de
        ld a,(hl)
        bit 2,a
        jr nz,pawn_piece
        bit 6,a
        jr nz,king_piece
        bit 3,a
        jr nz,slider_piece
knight_piece:
        ld hl,$781e
        call $7800
        jr emit_separator
king_piece:
        ld hl,$7827
        call $7800
        jr emit_separator
pawn_piece:
        db $dd,$7c
        or a
        jr z,white_pawn
        call $7605
        jr emit_separator
white_pawn:
        call $7600
        jr emit_separator
slider_piece:
        bit 4,a
        jr z,rook_piece
        bit 5,a
        jr z,bishop_piece
        ld hl,$7732
        call $7700
        jr emit_separator
rook_piece:
        ld hl,$7728
        call $7700
        jr emit_separator
bishop_piece:
        ld hl,$772d
        call $7700
emit_separator:
        ld a,$88
        ld (de),a
        inc de
next_square:
        inc b
        bit 3,b
        jr nz,row_skip
        jr scan_square
row_skip:
        ld a,b
        and $f0
        add a,$10
        ld b,a
        bit 7,b
        ret nz
        jr scan_square
