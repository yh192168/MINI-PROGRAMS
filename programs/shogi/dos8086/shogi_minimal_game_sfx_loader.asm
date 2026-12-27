bits 16
cpu 8086
org 0x100

%include "build/shogi-minimal-game-v6-sfx.inc"

start:
    cld
    push cs
    pop ds
    push cs
    pop es
    mov si,packed
    mov di,0x2000
    mov bx,dict
.next:
    lodsb
    cmp al,SFX_END_MARKER
    je .done
    cmp al,SFX_CODE_START
    jb .literal
    cmp al,SFX_CODE_END
    ja .literal
    sub al,SFX_CODE_START
    mov ah,al
    xlat
    stosb
    mov al,ah
    add al,SFX_CODE_COUNT
    xlat
    stosb
    jmp short .next
.literal:
    stosb
    jmp short .next
.done:
    jmp 0x2000

packed:
    incbin "build/shogi-minimal-game-v6-sfx-stream.bin"
dict:
    incbin "build/shogi-minimal-game-v6-sfx-dict.bin"
