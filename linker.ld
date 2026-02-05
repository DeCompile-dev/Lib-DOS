OUTPUT_FORMAT("binary")

SECTIONS
{
    . = 0x10000;

    .text ALIGN(16) : {
        *(.text)
    }

    .data ALIGN(16) : {
        *(.data)
        *(.rodata)
    }

    .bss ALIGN(16) : {
        *(.bss)
    }
}