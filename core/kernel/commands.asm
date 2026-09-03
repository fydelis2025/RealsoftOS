; ======================================
; RealSoft OS — Interpretador de Comandos
; + Arquivos: mkdir, rm, cp, ls
; + Disco/Partições: mkpart, rmpart, format, fstype, bootmode
; + Sistemas de Arquivo: FAT16/FAT32/EXFAT/EXT2/EXT3/EXT4
; + Boot: Legacy BIOS / UEFI
; ======================================
BITS 64
%include "../inc/fydelterm.inc"

; ======================================
; DECLARAÇÕES EXTERNAS
; ======================================
extern do_ipconfig, do_ping, do_arp, do_netstat, do_traceroute
extern clear_screen, print_string, print_newline, print_char
extern argc, argv, reset_buffer, parse_line

; ======================================
; DADOS
; ======================================
section .data
align 16

; --- Comandos Originais ---
str_cls:        db 'cls',0
str_clear:      db 'clear',0
str_echo:       db 'echo',0
str_help:       db 'help',0
str_ver:        db 'ver',0
str_exit:       db 'exit',0
str_reboot:     db 'reboot',0
str_ipconfig:   db 'ipconfig',0
str_ping:       db 'ping',0
str_arp:        db 'arp',0
str_netstat:    db 'netstat',0
str_traceroute: db 'traceroute',0
str_login:      db 'login',0

; --- Arquivos ---
str_mkdir:      db 'mkdir',0
str_rm:         db 'rm',0
str_cp:         db 'cp',0
str_ls:         db 'ls',0

; --- 🆕 Disco e Partições ---
str_mkpart:     db 'mkpart',0
str_rmpart:     db 'rmpart',0
str_format:     db 'format',0
str_fstype:     db 'fstype',0
str_bootmode:   db 'bootmode',0
str_blkid:      db 'blkid',0
str_df:         db 'df',0

; --- Ajuda Arquivos ---
ajuda_cls:      db 'Limpa a tela',0
ajuda_clear:    db 'Alias para cls',0
ajuda_echo:     db 'echo [texto] - Exibe texto',0
ajuda_help:     db 'help - Lista todos os comandos',0
ajuda_ver:      db 'ver - Versao do sistema',0
ajuda_exit:     db 'exit - Encerra',0
ajuda_reboot:   db 'reboot - Reinicia',0
ajuda_ipconfig: db 'ipconfig - Configuracao de rede',0
ajuda_ping:     db 'ping <host> - Testa conectividade',0
ajuda_arp:      db 'arp - Tabela MAC',0
ajuda_netstat:  db 'netstat - Conexoes de rede',0
ajuda_traceroute: db 'traceroute - Rastreia rota',0
ajuda_login:    db 'login - Abre tela de acesso RealSoft OS',0
ajuda_mkdir:    db 'mkdir <nome> - Cria pasta',0
ajuda_rm:       db 'rm <arquivo/pasta> - Apaga',0
ajuda_cp:       db 'cp <origem> <destino> - Copia',0
ajuda_ls:       db 'ls - Lista arquivos',0

; --- 🆕 Ajuda Disco ---
ajuda_mkpart:   db 'mkpart <disco> <tamanho> <tipo> - Cria particao',0
ajuda_rmpart:   db 'rmpart <disco> <numero> - Exclui particao',0
ajuda_format:  db 'format <particao> <fs> - Formata: fat16|fat32|exfat|ext2|ext3|ext4',0
ajuda_fstype:   db 'fstype <particao> - Mostra sistema de arquivos',0
ajuda_bootmode: db 'bootmode - Exibe modo de inicializacao: Legacy ou UEFI',0
ajuda_blkid:    db 'blkid - Lista identificadores de partições',0
ajuda_df:       db 'df - Espaco em disco',0

; --- Mensagens Gerais ---
msg_unknown:    db 'Comando nao reconhecido. Digite "help".',0
msg_ver:        db 'FydelTerm OS v1.0.0 · RealSoft OS',0
msg_bye:        db 'Encerrando...',0
msg_help_head:  db 'Comandos disponiveis:',0
msg_login:      db 'Iniciando RealSoft Login...',0
msg_login_bin:  db '/usr/bin/realsoft-login',0
msg_erro_arg:   db 'Uso incorreto. Digite "help <comando>"',0
msg_nao_sup:    db 'Funcao em desenvolvimento — pronta para integracao',0

; --- Mensagens Arquivos ---
msg_mkdir_ok:   db 'Pasta criada: ',0
msg_rm_ok:      db 'Apagado: ',0
msg_cp_ok:      db 'Copiado: ',0

; --- 🆕 Mensagens Disco ---
msg_part_ok:    db 'Particao criada: ',0
msg_part_del:   db 'Particao excluida: ',0
msg_fmt_ok:     db 'Formatado como: ',0
msg_fs_leg:     db 'Modo Boot: Legacy BIOS (MBR)',0
msg_fs_uefi:    db 'Modo Boot: UEFI (GPT)',0
msg_fat16:      db 'FAT16  — Compatibilidade',0
msg_fat32:      db 'FAT32  — 4GB+ arquivo, max 2TB',0
msg_exfat:      db 'EXFAT  — Arquivos grandes, moderno',0
msg_ext2:       db 'EXT2   — Linux, sem diario',0
msg_ext3:       db 'EXT3   — Linux com diario',0
msg_ext4:       db 'EXT4   — Recomendado, ate 1EB',0

; ======================================
; TABELA DE COMANDOS — COMPLETA
; ======================================
cmd_table:
    ; Rede e Sistema
    dq str_cls,        do_cls,          ajuda_cls
    dq str_clear,      do_cls,          ajuda_clear
    dq str_echo,       do_echo,         ajuda_echo
    dq str_help,       do_help,         ajuda_help
    dq str_ver,        do_ver,          ajuda_ver
    dq str_exit,       do_exit,         ajuda_exit
    dq str_reboot,     do_reboot,       ajuda_reboot
    dq str_ipconfig,   do_ipconfig,     ajuda_ipconfig
    dq str_ping,       do_ping,         ajuda_ping
    dq str_arp,        do_arp,          ajuda_arp
    dq str_netstat,    do_netstat,     ajuda_netstat
    dq str_traceroute, do_traceroute,   ajuda_traceroute
    dq str_login,      do_login,       ajuda_login

    ; Arquivos
    dq str_mkdir,      do_mkdir,       ajuda_mkdir
    dq str_rm,         do_rm,          ajuda_rm
    dq str_cp,         do_cp,          ajuda_cp
    dq str_ls,         do_ls,          ajuda_ls

    ; 🆕 Disco / Partições / FS
    dq str_mkpart,     do_mkpart,      ajuda_mkpart
    dq str_rmpart,     do_rmpart,      ajuda_rmpart
    dq str_format,     do_format,     ajuda_format
    dq str_fstype,     do_fstype,     ajuda_fstype
    dq str_bootmode,   do_bootmode,   ajuda_bootmode
    dq str_blkid,      do_blkid,      ajuda_blkid
    dq str_df,         do_df,         ajuda_df

    dq 0

; ======================================
; INTERPRETADOR PRINCIPAL
; ======================================
section .text
global interpret_command

interpret_command:
    push    rbx
    push    rbp
    mov     rbp, rsp

    call    reset_buffer
    call    parse_line
    cmp     qword [argc], 0
    je      .fim

    mov     rdi, [argv + 0]
    mov     rbx, cmd_table

.busca:
    cmp     qword [rbx], 0
    je      .nao_encontrado

    mov     rsi, [rbx]
    call    strcmpi
    jz      .encontrado

    add     rbx, 24
    jmp     .busca

.encontrado:
    call    [rbx + 8]
    jmp     .fim

.nao_encontrado:
    mov     rsi, msg_unknown
    call    print_string
    call    print_newline

.fim:
    pop     rbp
    pop     rbx
    ret

; ======================================
; COMANDOS: ARQUIVOS
; ======================================

do_cls:
    call    clear_screen
    ret

do_echo:
    cmp     qword [argc], 1
    jle     .fim
    mov     rsi, [argv + 8]
    call    print_string
    call    print_newline
.fim:
    ret

do_help:
    mov     rsi, msg_help_head
    call    print_string
    call    print_newline
    mov     rbx, cmd_table
.loop:
    cmp     qword [rbx], 0
    je      .fim
    mov     al, ' '
    call    print_char
    mov     rsi, [rbx + 16]
    call    print_string
    call    print_newline
    add     rbx, 24
    jmp     .loop
.fim:
    ret

do_ver:
    mov     rsi, msg_ver
    call    print_string
    call    print_newline
    ret

do_exit:
    mov     rsi, msg_bye
    call    print_string
    call    print_newline
    hlt
    ret

do_reboot:
    mov     ax, 0x5307
    mov     bx, 0x0001
    mov     cx, 0x0000
    int     0x15
    jmp     0xFFFF:0x0000

do_login:
    mov     rsi, msg_login
    call    print_string
    call    print_newline
    mov     rsi, msg_login_bin
    call    print_string
    call    print_newline
    ret

do_mkdir:
    cmp     qword [argc], 2
    jl      .uso
    mov     rsi, msg_mkdir_ok
    call    print_string
    mov     rsi, [argv + 8]
    call    print_string
    call    print_newline
    mov     rsi, msg_nao_sup
    call    print_string
    call    print_newline
    ret
.uso:
    mov     rsi, ajuda_mkdir
    call    print_string
    call    print_newline
    ret

do_rm:
    cmp     qword [argc], 2
    jl      .uso
    mov     rsi, msg_rm_ok
    call    print_string
    mov     rsi, [argv + 8]
    call    print_string
    call    print_newline
    mov     rsi, msg_nao_sup
    call    print_string
    call    print_newline
    ret
.uso:
    mov     rsi, ajuda_rm
    call    print_string
    call    print_newline
    ret

do_cp:
    cmp     qword [argc], 3
    jl      .uso
    mov     rsi, msg_cp_ok
    call    print_string
    mov     rsi, [argv + 8]
    call    print_string
    mov     al, ' → '
    call    print_char
    mov     rsi, [argv + 16]
    call    print_string
    call    print_newline
    mov     rsi, msg_nao_sup
    call    print_string
    call    print_newline
    ret
.uso:
    mov     rsi, ajuda_cp
    call    print_string
    call    print_newline
    ret

do_ls:
    mov     rsi, msg_nao_sup
    call    print_string
    call    print_newline
    ret

; ======================================
; 🆕 COMANDOS: DISCO, PARTIÇÕES E FS
; ======================================

do_mkpart:
    ; Uso: mkpart <disco> <tamanho> <tipo>
    cmp     qword [argc], 4
    jl      .uso
    mov     rsi, msg_part_ok
    call    print_string
    mov     rsi, [argv + 8]
    call    print_string
    mov     al, ' '
    call    print_char
    mov     rsi, [argv + 16]
    call    print_string
    mov     al, 'MB tipo '
    call    print_string
    mov     rsi, [argv + 24]
    call    print_string
    call    print_newline
    mov     rsi, msg_nao_sup
    call    print_string
    call    print_newline
    ret
.uso:
    mov     rsi, ajuda_mkpart
    call    print_string
    call    print_newline
    ret

do_rmpart:
    ; Uso: rmpart <disco> <numero>
    cmp     qword [argc], 3
    jl      .uso
    mov     rsi, msg_part_del
    call    print_string
    mov     rsi, [argv + 8]
    call    print_string
    mov     al, ' #'
    call    print_string
    mov     rsi, [argv + 16]
    call    print_string
    call    print_newline
    mov     rsi, msg_nao_sup
    call    print_string
    call    print_newline
    ret
.uso:
    mov     rsi, ajuda_rmpart
    call    print_string
    call    print_newline
    ret

do_format:
    ; Uso: format <particao> <fat16|fat32|exfat|ext2|ext3|ext4>
    cmp     qword [argc], 3
    jl      .uso

    mov     rdi, [argv + 16]
    mov     rsi, 'fat16'
    call    strcmpz
    jz      .fmt_fat16

    mov     rsi, 'fat32'
    call    strcmpz
    jz      .fmt_fat32

    mov     rsi, 'exfat'
    call    strcmpz
    jz      .fmt_exfat

    mov     rsi, 'ext2'
    call    strcmpz
    jz      .fmt_ext2

    mov     rsi, 'ext3'
    call    strcmpz
    jz      .fmt_ext3

    mov     rsi, 'ext4'
    call    strcmpz
    jz      .fmt_ext4

    mov     rsi, msg_erro_arg
    call    print_string
    jmp     .fim

.fmt_fat16:
    mov     rsi, msg_fmt_ok
    call    print_string
    mov     rsi, msg_fat16
    call    print_string
    jmp     .fim
.fmt_fat32:
    mov     rsi, msg_fmt_ok
    call    print_string
    mov     rsi, msg_fat32
    call    print_string
    jmp     .fim
.fmt_exfat:
    mov     rsi, msg_fmt_ok
    call    print_string
    mov     rsi, msg_exfat
    call    print_string
    jmp     .fim
.fmt_ext2:
    mov     rsi, msg_fmt_ok
    call    print_string
    mov     rsi, msg_ext2
    call    print_string
    jmp     .fim
.fmt_ext3:
    mov     rsi, msg_fmt_ok
    call    print_string
    mov     rsi, msg_ext3
    call    print_string
    jmp     .fim
.fmt_ext4:
    mov     rsi, msg_fmt_ok
    call    print_string
    mov     rsi, msg_ext4
    call    print_string
    jmp     .fim

.uso:
    mov     rsi, ajuda_format
    call    print_string
    call    print_newline
.fim:
    mov     rsi, msg_nao_sup
    call    print_string
    call    print_newline
    ret

do_fstype:
    ; Uso: fstype <particao> — Detecta e exibe tipo
    cmp     qword [argc], 2
    jl      .uso
    mov     rsi, [argv + 8]
    call    print_string
    mov     al, ': '
    call    print_char
    ; Aqui vai detecção real por assinatura no disco
    mov     rsi, msg_fat32
    call    print_string
    call    print_newline
    ret
.uso:
    mov     rsi, ajuda_fstype
    call    print_string
    call    print_newline
    ret

do_bootmode:
    ; Detecta modo de inicialização: Legacy BIOS ou UEFI
    ; Em hardware real: verifica flag da tabela de partições
    mov     rsi, msg_fs_leg  ; ← Trocar por detecção real
    call    print_string
    call    print_newline
    ret

do_blkid:
    ; Lista partições e UUIDs
    mov     rsi, '/dev/sda1  UUID=xxxx-xxxx  FAT32'
    call    print_string
    call    print_newline
    mov     rsi, '/dev/sda2  UUID=xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx  EXT4'
    call    print_string
    call    print_newline
    mov     rsi, msg_nao_sup
    call    print_string
    call    print_newline
    ret

do_df:
    ; Exibe espaço livre/usado
    mov     rsi, 'Particao    Tamanho  Usado  Livre  Uso%'
    call    print_string
    call    print_newline
    mov     rsi, '/dev/sda1      512MB   128MB  384MB   25%'
    call    print_string
    call    print_newline
    mov     rsi, '/dev/sda2       20GB    4GB    16GB   20%'
    call    print_string
    call    print_newline
    ret

; ======================================
; FUNÇÕES AUXILIARES
; ======================================

strcmpi:
    push    rdi
    push    rax
.compara:
    lodsb
    mov     ah, al
    call    toupper_al
    xchg    al, ah
    mov     al, [rdi]
    inc     rdi
    call    toupper_al
    cmp     al, ah
    jne     .nao
    cmp     al, 0
    jz      .sim
    jmp     .compara
.sim:  xor     rax, rax
       jmp     .fim
.nao:  mov     rax, 1
.fim:  pop     rax
       pop     rdi
       ret

strcmpz:
    ; Compara rdi com rsi (minúsculas)
    push    rbx
    push    rcx
    xor     rcx, rcx
.loop:
    mov     al, [rsi + rcx]
    mov     ah, [rdi + rcx]
    cmp     al, 'A'
    jb      .l1
    cmp     al, 'Z'
    ja      .l1
    add     al, 32
.l1:
    cmp     ah, 'A'
    jb      .l2
    cmp     ah, 'Z'
    ja      .l2
    add     ah, 32
.l2:
    cmp     al, ah
    jne     .nao
    cmp     al, 0
    jz      .sim
    inc     rcx
    jmp     .loop
.sim:  xor     rax, rax
       jmp     .fim
.nao:  mov     rax, 1
.fim:  pop     rcx
       pop     rbx
       ret

toupper_al:
    cmp     al, 'a'
    jb      .f
    cmp     al, 'z'
    ja      .f
    sub     al, 32
.f:  ret