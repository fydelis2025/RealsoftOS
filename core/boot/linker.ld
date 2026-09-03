/* ======================================
   RealSoft OS — Kernel Linker Script
   Arquitetura: x86_64 Long Mode
   Endereço de Carga: 0x7E00
   Alinhamento: Página de 4KB
   ====================================== */

ENTRY(_start)

SECTIONS
{
    /* Endereço base do kernel — DEVE coincidir com KERNEL_BASE em fydelterm.inc */
    . = 0x7E00;

    /* Alinha todas seções em limites de página (4KB) */
    . = ALIGN(4096);

    /* ------------------------------
       Seção de Código (.text)
       Executável, Somente Leitura
       ------------------------------ */
    .text ALIGN(4096) :
    {
        *(.multiboot)      /* Cabeçalho multiboot, se houver */
        *(.text.start)     /* Ponto de entrada */
        *(.text)            /* Código principal */
        *(.text.*)          /* Funções específicas */
    }

    /* ------------------------------
       Seção de Dados Somente Leitura
       Strings, constantes, tabelas
       ------------------------------ */
    .rodata ALIGN(4096) :
    {
        *(.rodata)          /* Dados constantes */
        *(.rodata.*)        /* Strings e mensagens */
    }

    /* ------------------------------
       Seção de Dados Inicializados
       Variáveis globais, ponteiros
       ------------------------------ */
    .data ALIGN(4096) :
    {
        *(.data)            /* Dados inicializados */
        *(.data.*)
    }

    /* ------------------------------
       Seção de Dados Não Inicializados
       Zero-initialized (BSS)
       Buffer, pilha, variáveis de estado
       ------------------------------ */
    .bss ALIGN(4096) :
    {
        *(COMMON)           /* Variáveis comuns */
        *(.bss)             /* BSS */
        *(.bss.*)
    }

    /* ------------------------------
       Símbolos úteis para código
       ------------------------------ */
    kernel_start = .;
    kernel_end   = .;
}