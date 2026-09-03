; ======================================
; RealSoft OS — Driver de Áudio
; Suporta: Intel HDA / AC97
; Bluetooth: Estrutura e comandos prontos
; ======================================
BITS 64
%include "../inc/fydelterm.inc"

; ======================================
; CONSTANTES — ÁUDIO
; ======================================
AUDIO_BASE_AC97     equ 0x100000   ; Base I/O AC97
AUDIO_BASE_HDA      equ 0x400000   ; Base MMIO Intel HDA

; Registradores AC97
AC97_RESET          equ 0x00
AC97_MASTER_VOL     equ 0x02
AC97_HEADPHONE_VOL  equ 0x04
AC97_MIC_VOL        equ 0x0E
AC97_ADC_RATE       equ 0x2C
AC97_POWERDOWN      equ 0x26

; Registradores HDA
HDA_GCAP            equ 0x00
HDA_GCTL            equ 0x08
HDA_WAKE_EN         equ 0x0C
HDA_STATESTS        equ 0x10
HDA_CMD             equ 0x40
HDA_RESP            equ 0x44
HDA_RINGBUF_BASE    equ 0x50

; Volumes
AUDIO_VOLUME_MIN    equ 0
AUDIO_VOLUME_MAX    equ 31
AUDIO_VOLUME_DEF    equ 15

; ======================================
; CONSTANTES — BLUETOOTH (Estrutura)
; ======================================
BT_RESET            equ 0x03
BT_READ_LOCAL_NAME   equ 0x14
BT_SET_SCAN_ENABLE  equ 0x0A
BT_INQUIRY          equ 0x01

; ======================================
; DADOS
; ======================================
section .data
align 16

; --- Comandos ---
str_audio:      db 'audio',0
str_vol:        db 'vol',0
str_mute:       db 'mute',0
str_sound:      db 'sound',0
str_bt:         db 'bluetooth',0
str_bt_scan:    db 'bt-scan',0
str_bt_pair:    db 'bt-pair',0

; --- Ajuda ---
ajuda_audio:    db 'audio status - Exibe controlador de audio',0
ajuda_vol:      db 'vol [0-31] - Ajusta volume (0=mudo, 31=max)',0
ajuda_mute:     db 'mute - Alterna mudo',0
ajuda_sound:    db 'sound <arquivo> - Toca amostra',0
ajuda_bt:       db 'bluetooth status - Exibe estado Bluetooth',0
ajuda_bt_scan:  db 'bt-scan - Procura dispositivos',0
ajuda_bt_pair:  db 'bt-pair <addr> - Emparelha dispositivo',0

; --- Mensagens Áudio ---
msg_audio_ok:   db 'Controlador de audio: ',0
msg_audio_no:   db 'Controlador de audio nao detectado',0
msg_vol_ok:     db 'Volume definido: ',0
msg_mute_on:    db 'Audio: MUDO',0
msg_mute_off:   db 'Audio: Ativo',0
msg_ac97:       db 'AC97 (Legado)',0
msg_hda:        db 'Intel HDA (HD Audio)',0
msg_playing:    db 'Reproduzindo...',0
msg_not_supp:   db 'Recurso em desenvolvimento',0

; --- Mensagens Bluetooth ---
msg_bt_ok:      db 'Bluetooth: Disponivel',0
msg_bt_no:      db 'Bluetooth: Nao suportado',0
msg_bt_scan:    db 'Procurando dispositivos...',0
msg_bt_found:   db 'Dispositivos encontrados:',0
msg_bt_off:     db 'Bluetooth: Desativado',0

; --- Estado ---
audio_type:     dd 0    ; 0=nenhum, 1=AC97, 2=HDA
audio_volume:   db AUDIO_VOLUME_DEF
audio_muted:    db 0
bt_present:     db 0

; ======================================
; TABELA DE COMANDOS (para integrar no commands.asm)
; ======================================
; dq str_audio,     do_audio,      ajuda_audio
; dq str_vol,       do_vol,        ajuda_vol
; dq str_mute,      do_mute,       ajuda_mute
; dq str_sound,     do_sound,     ajuda_sound
; dq str_bt,        do_bt,         ajuda_bt
; dq str_bt_scan,   do_bt_scan,   ajuda_bt_scan
; dq str_bt_pair,   do_bt_pair,   ajuda_bt_pair

; ======================================
; INICIALIZAÇÃO DO DRIVER
; ======================================
section .text
global audio_init
global audio_status
global audio_set_volume
global audio_mute_toggle
global bt_init

; --------------------------------------
; audio_init — Detecta e inicializa controlador
; --------------------------------------
audio_init:
    push rax
    push rdx

    ; Tenta detectar Intel HDA via PCI/Memory
    mov eax, [VIDEO_TEXT_BASE + 0x4000]  ; Espaço reservado para HDA
    cmp eax, 0x44434148                   ; Assinatura "HDA "
    je  .init_hda

    ; Tenta AC97
    mov dx, AUDIO_BASE_AC97 + AC97_RESET
    out dx, ax
    mov dx, AUDIO_BASE_AC97 + AC97_RESET
    in  ax, dx
    cmp ax, 0x0001
    je  .init_ac97

    ; Nenhum encontrado
    mov byte [audio_type], 0
    jmp .fim

.init_ac97:
    mov byte [audio_type], 1
    ; Liga saída e microfone
    mov dx, AUDIO_BASE_AC97 + AC97_POWERDOWN
    mov ax, 0x0000
    out dx, ax
    jmp .fim

.init_hda:
    mov byte [audio_type], 2
    ; Reinicia controlador HDA
    mov eax, 1
    mov [AUDIO_BASE_HDA + HDA_GCTL], eax
    jmp .fim

.fim:
    pop rdx
    pop rax
    ret

; --------------------------------------
; audio_status — Exibe controlador ativo
; --------------------------------------
audio_status:
    mov esi, msg_audio_ok
    call print_string

    cmp byte [audio_type], 1
    je  .tipo_ac97
    cmp byte [audio_type], 2
    je  .tipo_hda

    mov esi, msg_audio_no
    jmp .exibe

.tipo_ac97:
    mov esi, msg_ac97
    jmp .exibe
.tipo_hda:
    mov esi, msg_hda

.exibe:
    call print_string
    call print_newline

    ; Exibe volume
    cmp byte [audio_muted], 1
    je  .exibe_mudo

    mov esi, msg_vol_ok
    call print_string
    movzx rax, byte [audio_volume]
    call print_dec
    call print_newline
    ret

.exibe_mudo:
    mov esi, msg_mute_on
    call print_string
    call print_newline
    ret

; --------------------------------------
; audio_set_volume rdi=valor (0-31)
; --------------------------------------
audio_set_volume:
    cmp rdi, AUDIO_VOLUME_MAX
    ja  .limita_max
    cmp rdi, AUDIO_VOLUME_MIN
    jb  .limita_min
    jmp .aplica

.limita_max:
    mov rdi, AUDIO_VOLUME_MAX
    jmp .aplica
.limita_min:
    mov rdi, AUDIO_VOLUME_MIN

.aplica:
    mov [audio_volume], dil
    mov byte [audio_muted], 0

    cmp byte [audio_type], 1
    je  .ac97_vol
    cmp byte [audio_type], 2
    je  .hda_vol
    ret

.ac97_vol:
    ; Volume esquerdo + direito
    mov ax, di
    shl ax, 8
    or  ax, di
    mov dx, AUDIO_BASE_AC97 + AC97_MASTER_VOL
    out dx, ax
    ret

.hda_vol:
    ; Comando de volume via comando HDA
    mov eax, edi
    mov [AUDIO_BASE_HDA + HDA_CMD], eax
    ret

; --------------------------------------
; audio_mute_toggle — Alterna mudo
; --------------------------------------
audio_mute_toggle:
    xor byte [audio_muted], 1

    cmp byte [audio_type], 1
    je  .ac97_mute
    cmp byte [audio_type], 2
    je  .hda_mute
    ret

.ac97_mute:
    mov dx, AUDIO_BASE_AC97 + AC97_MASTER_VOL
    cmp byte [audio_muted], 1
    je  .ac97_silen

    ; Restaura volume
    mov al, [audio_volume]
    mov ah, al
    shl eax, 8
    or  al, [audio_volume]
    out dx, ax
    ret

.ac97_silen:
    mov ax, 0x8000
    out dx, ax
    ret

.hda_mute:
    mov eax, [audio_muted]
    mov [AUDIO_BASE_HDA + HDA_CMD], eax
    ret

; --------------------------------------
; bt_init — Detecta Bluetooth (Estrutura pronta)
; --------------------------------------
bt_init:
    mov byte [bt_present], 0
    ; TODO: Verificar dispositivo PCI/USB Bluetooth
    ; Se encontrado: mov byte [bt_present], 1
    ret

; --------------------------------------
; COMANDOS DO TERMINAL
; --------------------------------------

do_audio:
    call audio_status
    ret

do_vol:
    cmp qword [argc], 2
    jl  .uso
    mov rdi, [argv + 8]
    call str_to_int
    call audio_set_volume
    mov esi, msg_vol_ok
    call print_string
    mov rdi, rax
    call print_dec
    call print_newline
    ret
.uso:
    mov esi, ajuda_vol
    call print_string
    call print_newline
    ret

do_mute:
    call audio_mute_toggle
    cmp byte [audio_muted], 1
    je  .sim
    mov esi, msg_mute_off
    jmp .fim
.sim:
    mov esi, msg_mute_on
.fim:
    call print_string
    call print_newline
    ret

do_sound:
    mov esi, msg_playing
    call print_string
    call print_newline
    mov esi, msg_not_supp
    call print_string
    call print_newline
    ret

do_bt:
    cmp byte [bt_present], 1
    je  .ok
    mov esi, msg_bt_no
    jmp .fim
.ok:
    mov esi, msg_bt_ok
.fim:
    call print_string
    call print_newline
    ret

do_bt_scan:
    cmp byte [bt_present], 0
    je  .nao
    mov esi, msg_bt_scan
    call print_string
    call print_newline
    mov esi, msg_bt_found
    call print_string
    call print_newline
    mov esi, msg_not_supp
    call print_string
    call print_newline
    ret
.nao:
    mov esi, msg_bt_no
    call print_string
    call print_newline
    ret

do_bt_pair:
    mov esi, msg_not_supp
    call print_string
    call print_newline
    ret

; ======================================
; FUNÇÕES AUXILIARES
; ======================================
str_to_int:
    ; Converte string em RDI → inteiro em RAX
    xor rax, rax
    xor rcx, rcx
.loop:
    mov cl, [rdi]
    cmp cl, '0'
    jb  .fim
    cmp cl, '9'
    ja  .fim
    sub cl, '0'
    imul rax, 10
    add rax, rcx
    inc rdi
    jmp .loop
.fim:
    ret

print_dec:
    ; Imprime inteiro em RDI
    push rbx
    push rdx
    mov rax, rdi
    mov rbx, 10
    push 10
.div:
    xor rdx, rdx
    div rbx
    add dl, '0'
    push rdx
    test rax, rax
    jnz .div
.imp:
    pop rdx
    cmp rdx, 10
    je  .fim
    mov al, dl
    call print_char
    jmp .imp
.fim:
    pop rdx
    pop rbx
    ret

print_string:
    ; Imprime string em RSI
    push rsi
    push rax
.l:  lodsb
    test al, al
    jz  .f
    call print_char
    jmp .l
.f:  pop rax
    pop rsi
    ret

print_newline:
    mov al, 10
    call print_char
    mov al, 13
    call print_char
    ret

print_char:
    ; Al = caractere — usa rotina de vídeo
    push rbx
    mov ah, 0x0E
    mov bx, 0x0F
    int 0x10
    pop rbx
    ret