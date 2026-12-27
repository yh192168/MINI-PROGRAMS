; 34-byte terminal chess loop for the reduced 0x88 profile.
; GAME_START initializes and displays the standard position.
; GAME_TURN is also an entry point for an already initialized board.
; White inputs are checked against legal moves; invalid moves retry.
; Black applies the first legal move. '#' is printed when either side has no moves.
        org 32256
game_start:
        call $7d00
        call $7d80
game_turn:
        call $7cc0
        jr nz,white_has_moves
        ld a,'#'
        rst 16
        ret
white_has_moves:
        jr nc,game_turn
        call $7d80
        call $7c20
        jr nz,black_has_moves
        ld a,'#'
        rst 16
        ret
black_has_moves:
        call $7d80
        jr game_turn
