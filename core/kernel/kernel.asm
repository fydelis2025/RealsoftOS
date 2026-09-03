; ======================================
; Kernel FydelTerm OS
; Loop Principal · Terminal Interativo
; ======================================
BITS 64
%include "fydelterm.inc"

org KERNEL_BASE

; --- Importações Externas ---
extern clear_screen, print_string, print_char, print_newline
extern get_key, add_char, read_command, reset_buffer
extern parse_line, interpret_command, argc

; --- Dados do Kernel ---
section .data
msg_welcome db 'FydelTerm OS v1.0.0 (x86_64 Long Mode)',0
prompt      db 'FydelTerm> ',0

; --- Início ---
section .text
global start
start:
    call    clear_screen
    mov     rsi, msg_welcome
    call    print_string
    call    print_newline

main_loop:
    mov     rsi, prompt
    call    print_string

.le_tecla:
    call    get_key
    cmp     al, KEY_ENTER
    je      .executa
    cmp     al, KEY_NULL
    je      .le_tecla

    call    add_char
    call    eco_tecla
    jmp     .le_tecla

.executa:
    cmp     qword [argc], 0
    je      .vazio

    mov     al, KEY_ENTER
    call    print_char
    call    read_command
    call    interpret_command
    call    reset_buffer
    jmp     main_loop

.vazio:
    mov     al, KEY_ENTER
    call    print_char
    call    reset_buffer
    jmp     main_loop

; --- Eco de tecla digitada ---
eco_tecla:
    push    rax
    cmp     al, KEY_BACKSPACE
    jne     .imprime
    call    print_char
    mov     al, ' '
    call    print_char
    mov     al, KEY_BACKSPACE
    jmp     .fim
.imprime:
    call    print_char
.fim:
    pop     rax
    ret