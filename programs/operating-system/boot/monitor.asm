bits 16
cpu 8086
org 7C00h

start:
    jmp 0000h:boot

boot:
    cli
    cld
    xor ax, ax
    mov ds, ax
    mov ss, ax
    mov sp, 7C00h
    sti
    mov si, banner
    call puts

.command:
    mov si, prompt
    call puts
    xor ah, ah
    int 16h
    cmp al, 'h'
    je .help
    cmp al, 'c'
    je .clear
    cmp al, 'r'
    je .reboot
    mov ah, 0Eh
    xor bh, bh
    int 10h
    mov al, 13
    int 10h
    mov al, 10
    int 10h
    jmp .command

.help:
    mov si, help_text
    call puts
    jmp .command

.clear:
    mov ax, 0600h
    mov bh, 07h
    xor cx, cx
    mov dx, 184Fh
    int 10h
    jmp .command

.reboot:
    int 19h
    jmp .reboot

puts:
    lodsb
    test al, al
    jz .done
    mov ah, 0Eh
    xor bh, bh
    int 10h
    jmp puts
.done:
    ret

banner db 13,10,'MINI-OS monitor v0.1',13,10,0
prompt db '>',0
help_text db 13,10,'H help  C clear  R reboot',13,10,0

times 510-($-$$) db 0
dw 0AA55h
