bits 16
cpu 8086
org 0x100

; 100-byte track: return one Black pseudo-legal adjacent move.
; Caller supplies a 10x13 mailbox at 1000h:
;   1000h = leading guard; 1001h..1082h = 10x13 mailbox.
;   00 = sentinel, 80h = empty, 01..08 = Black, 81h..88h = White.
; Only the first step of sliders is considered. No promotions or hands.
; Returns AX = (destination << 8) | source; AX=0 means no move.

board equ 0x1001

start:
    cld
    mov bp,board
    mov cx,130
.scan:
    mov al,[bp]
    or al,al
    js .next
    mov bx,piece_offsets
    xlat
    cbw
    xchg ax,si
    add si,bx
.direction:
    lodsb
    or al,al
    jz .next
    mov bx,bp
    add bl,al
    mov al,[bx]
    or al,al
    js .emit
    jmp short .direction
.emit:
    mov ax,bp
    mov ah,bl
    ret
.next:
    inc bp
    loop .scan
    xor ax,ax
    ret

piece_offsets:
    db 0,9,9,11,14,20,27,32,37

; Signed one-square deltas; zero terminates each piece's list.
; Index 1/2 share pawn/lance's forward step.
directions:
    db 0xf6,0
    db 0xeb,0xed,0
    db 0xf5,0xf6,0xf7,0x09,0x0b,0
    db 0xf5,0xf6,0xf7,0xff,0x01,0x0a,0
    db 0xf5,0xf7,0x09,0x0b,0
    db 0xf6,0xff,0x01,0x0a,0
    db 0xf5,0xf6,0xf7,0xff,0x01,0x09,0x0a,0x0b,0
