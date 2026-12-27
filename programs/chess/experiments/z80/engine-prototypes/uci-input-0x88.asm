; 44-byte ZX Spectrum UCI-style coordinate input for the 0x88 board.
; Reads four lowercase characters via ROM KEY_INPUT ($10A8), echoes with RST 16.
; Returns D=source square, E=target square (rank*16 + file).
; Input: a1..h8 four-character coordinate move. No domain validation.
        org 31808
getmove:
        call getkey
        sub 'a'
        ld d,a
        call getkey
        sub '1'
        rlca
        rlca
        rlca
        rlca
        add a,d
        ld d,a
        call getkey
        sub 'a'
        ld e,a
        call getkey
        sub '1'
        rlca
        rlca
        rlca
        rlca
        add a,e
        ld e,a
        ret
getkey:
        call $10a8
        jr nc,getkey
        push af
        rst 16
        pop af
        ret
