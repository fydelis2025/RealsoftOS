; ======================================
; Bootloader FydelTerm OS
; Transição 16→64 bits · UEFI/Legacy BIOS
; ======================================
BITS 16
org 0x7C00

; --- Inicialização Zero Segura ---
xor     ax, ax
mov     ds, ax
mov     es, ax
mov     fs, ax
mov     gs, ax
mov     ss, ax
mov     sp, 0x7C00

; --- Modo de Vídeo ---
mov     ax, 0x0003
int     0x10

; --- Mensagem de Inicialização ---
mov     si, msg_boot
call    puts_16

; --- Transição Long Mode ---
cli
lgdt    [gdt_desc]

mov     eax, cr0
or      eax, 1
mov     cr0, eax

mov     eax, cr4
or      eax, 1 << 5
mov     cr4, eax

mov     ecx, 0xC0000080
rdmsr
or      eax, 1 << 8
wrmsr

jmp     CODE_SEL:init_long_mode

; --- Rotinas 16-bit ---
puts_16:
    pusha
    mov     ah, 0x0E
.put:
    lodsb
    test    al, al
    jz      .done
    int     0x10
    jmp     .put
.done:
    popa
    ret

; --- GDT 64-bit ---
align 8
gdt:
    dq 0x0000000000000000
gdt_code:
    dw 0xFFFF, 0x0000
    db 0x00, 0x9A, 0xAF, 0x00
gdt_data:
    dw 0xFFFF, 0x0000
    db 0x00, 0x92, 0xAF, 0x00
gdt_end:

gdt_desc:
    dw gdt_end - gdt - 1
    dq gdt

CODE_SEL equ gdt_code - gdt
DATA_SEL equ gdt_data - gdt

; --- Entrada 64-bit ---
BITS 64
init_long_mode:
    mov     ax, DATA_SEL
    mov     ds, ax
    mov     es, ax
    mov     fs, ax
    mov     gs, ax
    mov     ss, ax
    mov     rsp, STACK_TOP

    jmp     KERNEL_BASE

; --- Dados ---
msg_boot db 'FydelTerm OS · Inicializando...', 0

; --- Assinatura MBR ---
times 510 - ($ - $$) db 0
dw 0xAA55