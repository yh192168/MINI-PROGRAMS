; 17-byte black reply wrapper: filter -> first legal move -> apply.
; Entry assumes a preinitialized 0x88 board at $7F00.
; Returns B=source, C=target, A=captured piece; Z=1 if no legal move.
; Dependencies: legal filter $7B00, selector $7C00, apply routine $7A00.
        org 31776
black_reply:
        db $dd,$26,$02
        call $7b00
        ld hl,$b000
        call $7c00
        ret z
        call $7a00
        ret
