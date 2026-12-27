; 22-byte human white turn: generate legal list, read a1h8, validate, apply.
; Entry: board is preinitialized at $7F00.
; Returns Carry=1 if a legal move was applied, A=captured piece;
; Carry=0 if the entered move was not in the legal list.
; Calls legal filter $7B00, KEY_INPUT parser $7C40, matcher $7C80, apply $7A00.
        org 31936
human_turn:
        ld ixh,0
        call $7b00
        call $7c40
        ld b,d
        ld c,e
        ld hl,$b000
        call $7c80
        ret nc
        call $7a00
        ret
