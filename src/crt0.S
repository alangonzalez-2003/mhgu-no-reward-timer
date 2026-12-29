.syntax unified
.arm

/* First 0x80 bytes of .text hold the flat NroHeader (filled by elf2nro.py). */
.section ".text.crt0", "ax", %progbits
.align 2
.global forge_start
forge_start:
    .word 0
    .word forge_mod0 - forge_start
    .space 0x80 - 8, 0

/* Switch/Forge MOD0 header at the start of .rodata. */
.section ".rodata.mod0", "a", %progbits
.align 2
.global forge_mod0
forge_mod0:
    .ascii "MOD0"
    .word __dynamic_start__    - forge_mod0
    .word __bss_start__        - forge_mod0
    .word __bss_end__          - forge_mod0
    .word 0
    .word 0
    .word forge_module_runtime - forge_mod0

/* Reserved runtime space for nn::ro::LoadModule on Switch / Ryujinx. */
.section ".bss.module_runtime", "aw", %nobits
.align 3
.global forge_module_runtime
forge_module_runtime:
    .space 0xD0
