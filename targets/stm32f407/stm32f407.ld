/* Test programs on the STM32F407IG: 1 MB flash at 0x08000000; SRAM1 (112 KB) and SRAM2 (16 KB)
 * contiguous at 0x20000000 (RM0090 Rev 23, sections 2.3.1 and 2.4). The 64 KB CCM RAM is not
 * used. The stack starts at the top of RAM and grows down; newlib's heap starts at `end`. */
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

stack_top = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    .isr_vector : { KEEP(*(.isr_vector)) } > FLASH

    .text : {
        *(.text*)
        *(.rodata*)
        KEEP(*(.init))
        KEEP(*(.fini))
        . = ALIGN(4);
    } > FLASH

    .ARM.exidx : { *(.ARM.exidx*) } > FLASH
    .init_array : { KEEP(*(.init_array*)) } > FLASH
    .fini_array : { KEEP(*(.fini_array*)) } > FLASH

    data_load = LOADADDR(.data);
    .data : {
        data_start = .;
        *(.data*)
        . = ALIGN(4);
        data_end = .;
    } > RAM AT > FLASH

    .bss (NOLOAD) : {
        bss_start = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        bss_end = .;
    } > RAM

    end = .;
    _end = .;
}
