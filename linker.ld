ENTRY(_start)

SECTIONS
{
    . = 0x7E00;

    .text : {
        *(.text)
    }

    .rdata : ALIGN(4) {
        *(.rdata)
        *(.rodata)
    }

    .data : ALIGN(4) {
        *(.data)
    }

    .bss : ALIGN(4) {
        *(.bss)
    }
}
