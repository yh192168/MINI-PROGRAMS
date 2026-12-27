; 75-byte standard 0x88 chess position initializer.
; Clears the complete 256-byte board page at $7F00, then writes four ranks.
; Piece encoding matches the compact 0x88 modules.
        org 32000
init_position:
        ld hl,$7f00
        ld (hl),0
        ld de,$7f01
        ld bc,255
        ldir
        ld hl,start_position
        ld de,$7f00
        ld bc,8
        ldir
        ld e,$10
        ld b,8
        ldir
        ld e,$60
        ld b,8
        ldir
        ld e,$70
        ld b,8
        ldir
        ret
start_position:
        db $29,$11,$19,$39,$41,$19,$11,$29
        db $05,$05,$05,$05,$05,$05,$05,$05
        db $07,$07,$07,$07,$07,$07,$07,$07
        db $2b,$13,$1b,$3b,$43,$1b,$13,$2b
