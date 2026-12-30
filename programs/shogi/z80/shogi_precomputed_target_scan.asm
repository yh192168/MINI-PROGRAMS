; Z80 precomputed-target scan helper.
; CPU: strict base Z80.
; Caller ABI:
;   H = high byte of the board page
;   DE = address of a caller-supplied list of candidate low bytes
;   B = number of candidates (1..255)
; Board encoding: 00h = available (empty or capturable White); nonzero = blocked.
; Return: Z set and HL=target when the first available target is found.
;         Z clear and B=0 when every supplied target is blocked.
; The candidate list is already expanded to target addresses by the caller.
; No move geometry, source selection, ray generation, or list data is included.
; This is deliberately a narrower ABI than the 20-byte direction-list selector.

        org 0x8000

selector:
        ld a,(de)
        inc de
        ld l,a
        ld a,(hl)
        or a
        ret z
        djnz selector
        ret
