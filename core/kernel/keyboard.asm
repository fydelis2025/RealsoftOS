; ======================================
; Keyboard Driver FydelTerm
; Leitura via Controlador PS/2
; ======================================
BITS 64
%include "fydelterm.inc"

section .text
global get_key

get_key:
    in      al, 0x64
    test    al, 1
    jz      get_key
    in      al, 0x60

    cmp     al, 0x1C
    je      .enter
    cmp     al, 0x0E
    je      .bs
    cmp     al, 0x39
    je      .espaco
    cmp     al, 0x0F
    je      .tab

    mov     rcx, scancodes
    xlatb
    ret

.enter:
    mov     al, KEY_ENTER
    ret
.bs:
    mov     al, KEY_BACKSPACE
    ret
.espaco:
    mov     al, KEY_SPACE
    ret
.tab:
    mov     al, KEY_TAB
    ret

section .rodata
align 16
scancodes:
    db 0,27,'1234567890-=',8
    db 'qwertyuiop[]',10
    db 'asdfghjkl;''`',0
    db '\zxcvbnm,./',0
    times 128-($-scancodes) db 0