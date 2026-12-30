bits 16
cpu 8086
org 0x100

; Compact piece-class ABI: 1=Pawn/Lance, 2=Knight, 3=Silver, 4=Gold,
; 5=Bishop, 6=Rook, 7=King. Caller supplies the encoded 10x13 mailbox.
; 00 = sentinel, 80h = empty, 81h..87h = White piece classes.
; Sliders are one-step only. No promotion, hands, drops or king-safety test.
; Caller ABI before entry: DI=mailbox start (1001h), CX=130, DF=0.
; On success returns DI=source address, BX=target address, CF=0.
; No move returns CF=1.


start:

.scan:
    mov al,[di]
    or al,al
    js .next
    push cx
    xor dh,dh
    cmp al,2
    cbw
    xchg ax,si
    mov dl,[piece_masks+si]
    jne .regular
    mov dh,3
.regular:
    mov si,directions
    mov cl,10
.direction:
    shr dx,1
    lodsb
    jnc .loop
    mov bx,di
    add bl,al
    test byte [bx],0x80
    js .emit
.loop:
    loop .direction
    pop cx
.next:
    inc di
    loop .scan
    stc
    ret
.emit:
    pop cx
    ret

; Piece classes 1 and 2 share the same one-step contract as the original
; Pawn/Lance and Knight; the caller maps original piece codes 1,2 -> 1 and
; 3..8 -> 2..7. Knight class 2 uses mask 0x0300 in DH.
piece_masks:
    db 0,2,0,0xa7,0x5f,0xa5,0x5a,0xff

; Eight adjacent offsets followed by the two knight jumps.
directions:
    db 0xf5,0xf6,0xf7,0xff,0x01,0x09,0x0a,0x0b,0xeb,0xed
