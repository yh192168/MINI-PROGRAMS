; 8-byte deterministic first-legal-move selector.
; Entry: HL points to [source,destination] pairs terminated by $FF.
; Returns B=source, C=destination; Z=1 if no legal move, Z=0 otherwise.
        org 31744
select_first:
        ld a,(hl)
        cp $ff
        ret z
        ld b,a
        inc hl
        ld c,(hl)
        ret
