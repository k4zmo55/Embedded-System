/*
 * linker.ld — STM32F407VG için en küçük linker script.
 * Flash 0x0800 0000'dan, SRAM 0x2000 0000'dan başlar (RM0090, bellek haritası).
 * Ayrıntılısı Bölüm 13'te.
 */
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

_estack = ORIGIN(SRAM) + LENGTH(SRAM);    /* stack RAM'in sonundan aşağı büyür */

SECTIONS
{
    .isr_vector : { KEEP(*(.isr_vector)) } > FLASH
    .text       : { *(.text*) *(.rodata*) } > FLASH
}
