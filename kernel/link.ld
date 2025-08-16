ENTRY(kmain)
OUTPUT_FORMAT(elf64-x86-64)

PHDRS {
    text PT_LOAD FLAGS(5);    /* R-X */
    data PT_LOAD FLAGS(6);    /* RW- */
    rodata PT_LOAD FLAGS(4);  /* R-- */
}

SECTIONS {
    . = 0x100000;

    .text : {
        *(.text .text.*)
    } :text

    .rodata : {
        *(.rodata .rodata.*)
    } :rodata

    .data : {
        *(.data .data.*)
    } :data

    .bss : {
        *(.bss .bss.*)
        *(COMMON)
    } :data

    .stack : {
        . = ALIGN(16);
        _stack_bottom = .;
        . += 64K;
        _stack_top = .;
    } :data

    /DISCARD/ : {
        *(.eh_frame)
        *(.comment)
        *(.note.*)
    }
}