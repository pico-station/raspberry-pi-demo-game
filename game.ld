ENTRY(header)

MEMORY
{
    RAM (rwx) : ORIGIN = 0x20040000, LENGTH = 256K
}

SECTIONS
{
    /*  Make header the very first thing in the bin  */
    .text : {
        KEEP(*(.header))
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > RAM

    /* Game data */
    .data : {
        *(.data*)
        . = ALIGN(4);
    } > RAM

    /*  RAM  */
    .bss (NOLOAD) : {
        __bss_start = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end = .;
    } > RAM

    /* Not included in bin */
    /DISCARD/ : {
        *(.ARM.exidx*)
        *(.ARM.extab*)
        *(.comment)
    }
}
