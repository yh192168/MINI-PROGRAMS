; 30-byte human white turn: detect no legal moves, read, validate, apply.
; Entry: board is initialized at $7F00.
; Returns Z=1/C=0 if no legal moves; Z=0/C=0 if input is invalid;
; Z=0/C=1 if a legal move was applied (A=captured piece).
; Calls legal filter $7B00, KEY_INPUT parser $7C40, matcher $7C80, apply $7A00.
        org 31936
human_turn:
        db $dd,$26,$00
        call $7b00
        ld a,($b000)
        cp $ff
        ret z
        call $7c40
        ld b,d
        ld c,e
        ld hl,$b000
        call $7c80
        ret nc
        call $7a00
        cp $ff
        ret
