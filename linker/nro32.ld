OUTPUT_FORMAT(elf32-littlearm)
OUTPUT_ARCH(arm)
ENTRY(forge_start)

PHDRS
{
    text    PT_LOAD FLAGS(5); /* PF_R | PF_X */
    rodata  PT_LOAD FLAGS(4); /* PF_R */
    data    PT_LOAD FLAGS(6); /* PF_R | PF_W */
    dynamic PT_DYNAMIC;
}

SECTIONS
{
    PROVIDE(__start__ = 0x0);
    . = __start__;
    __code_start__ = .;

    .text : {
        HIDDEN(__text_start__ = .);
        KEEP(*(.text.crt0))
        *(.text .text.*)
        HIDDEN(__text_end__ = .);
    } :text

    .plt : {
        *(.plt .plt.*)
    } :text

    __code_end__ = .;

    /* Page-aligned .rodata starting with MOD0 */
    . = ALIGN(0x1000);
    __rodata_start__ = .;

    .rodata : {
        KEEP(*(.rodata.mod0))
        *(.rodata .rodata.*)
    } :rodata

    .hash     : { *(.hash) } :rodata
    .dynsym   : { *(.dynsym .dynsym.*) } :rodata
    .dynstr   : { *(.dynstr .dynstr.*) } :rodata

    __rel_dyn_start__ = .;
    .rel.dyn  : { *(.rel.dyn .rel.*) } :rodata
    __rel_dyn_end__ = .;

    __rel_plt_start__ = .;
    .rel.plt  : { *(.rel.plt) } :rodata
    __rel_plt_end__ = .;

    .note.gnu.build-id : { *(.note.gnu.build-id) } :rodata
    __rodata_end__ = .;

    /* Page-aligned .data */
    . = ALIGN(0x1000);
    __data_start__ = .;

    .data : {
        *(.data .data.*)
        *(.data.rel.ro.local*)
        *(.data.rel.ro .data.rel.ro.*)
    } :data

    __got_start__ = .;
    .got : {
        *(.got.plt)
        *(.igot.plt)
        *(.got)
        *(.igot)
    } :data
    __got_end__ = .;

    .dynamic : {
        HIDDEN(__dynamic_start__ = .);
        *(.dynamic)
    } :data :dynamic

    . = ALIGN(8);
    .init_array : {
        PROVIDE(__init_array_start__ = .);
        KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*)))
        KEEP(*(.init_array))
        PROVIDE(__init_array_end__ = .);
    } :data

    .fini_array : {
        PROVIDE(__fini_array_start__ = .);
        KEEP(*(SORT_BY_INIT_PRIORITY(.fini_array.*)))
        KEEP(*(.fini_array))
        PROVIDE(__fini_array_end__ = .);
    } :data

    __data_end__ = .;

    /* Page-aligned .bss starting right after the flat NRO file image */
    . = ALIGN(0x1000);

    .bss (NOLOAD) : {
        HIDDEN(__bss_start__ = .);
        KEEP(*(.bss.module_runtime))
        *(.bss .bss.*)
        *(COMMON)
        . = ALIGN(8);
        HIDDEN(__bss_end__ = .);
        . = ALIGN(0x1000);
    } :data

    __end__ = ABSOLUTE(.);

    /DISCARD/ : {
        *(.interp)
        *(.gnu.hash)
        *(.ARM.exidx*)
        *(.ARM.extab*)
        *(.eh_frame*)
        *(.comment)
        *(.note.GNU-stack)
    }
}
