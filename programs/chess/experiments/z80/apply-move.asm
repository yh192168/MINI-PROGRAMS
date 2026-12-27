; Apply one move to a 64-byte board at $9000.
; Input: D=source square (0..63), E=target square (0..63).
; Output: board[target]=board[source], board[source]=0.
; Captures overwrite the destination. No legality or turn checks.
        org 30000
apply_move:
        ld hl,$9000
        ld l,d
        ld a,(hl)
        ld (hl),0
        ld l,e
        ld (hl),a
        ret
