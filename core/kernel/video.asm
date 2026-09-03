; ======================================
; Video Driver FydelTerm
; Modo Texto 80×25 · Acesso Direto VRAM
; ======================================
BITS 64
%include "fydelterm.inc"

section .bss
cursor_pos resq 1

section .text
global clear_screen, print_string, print_char, print_newline

; --- Imprime AL ---
print_char:
    push    rax
    push    rbx
    push    rcx
    push    rdi

    mov     rdi, [cursor_pos]
    cmp     al, KEY_ENTER
    je      .nova_linha
    cmp     al, KEY_BACKSPACE
    je      .apaga

    mov     rbx, VIDEO_TEXT_BASE
    shl     rdi, 1
    mov     [rbx + rdi], ax
    inc     qword [cursor_pos]
    jmp     .verifica_rolagem

.apaga:
    cmp     qword [cursor_pos], 0
    je      .fim
    dec     qword [cursor_pos]
    jmp     .fim

.nova_linha:
    mov     rax, [cursor_pos]
    xor     rdx, rdx
    mov     rcx, 80
    div     rcx
    inc     rax
    mul     rcx
    mov     [cursor_pos], rax

.verifica_rolagem:
    cmp     qword [cursor_pos], 80*25
    jl      .fim
    call    scroll_up
    mov     qword [cursor_pos], 80*24

.fim:
    pop     rdi
    pop     rcx
    pop     rbx
    pop     rax
    ret

; --- Imprime string RSI ---
print_string:
    push    rax
    push    rsi
.prox:
    lodsb
    test    al, al
    jz      .fim
    call    print_char
    jmp     .prox
.fim:
    pop     rsi
    pop     rax
    ret

; --- Nova Linha ---
print_newline:
    push    rax
    mov     al, KEY_ENTER
    call    print_char
    pop     rax
    ret

; --- Limpa Tela ---
clear_screen:
    push    rax
    push    rcx
    push    rdi
    mov     rdi, VIDEO_TEXT_BASE
    mov     rcx, 80*25
    mov     rax, ' ' | (DEF_ATTR << 8)
    rep     stosw
    mov     qword [cursor_pos], 0
    pop     rdi
    pop     rcx
    pop     rax
    ret

; --- Rola tela 1 linha ---
scroll_up:
    push    rcx
    push    rsi
    push    rdi
    mov     rsi, VIDEO_TEXT_BASE + 80*2
    mov     rdi, VIDEO_TEXT_BASE
    mov     rcx, 80*24
    rep     movsw
    mov     rcx, 80
    mov     rax, ' ' | (DEF_ATTR << 8)
    rep     stosw
    pop     rdi
    pop     rsi
    pop     rcx
    ret