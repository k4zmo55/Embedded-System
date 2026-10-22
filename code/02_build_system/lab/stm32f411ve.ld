/*
 * stm32f411ve.ld — Lab 2.3 çözümü: şablonun linker script'i STM32F411VE için.
 *
 *   STM32F411VE: 512 KB Flash @ 0x0800 0000, 128 KB SRAM @ 0x2000 0000 (tek blok)
 *   STM32F407VG: 1 MB   Flash @ 0x0800 0000, 128 KB SRAM @ 0x2000 0000 (112 + 16 KB)
 *
 * Değişen tek şey MEMORY bloğundaki FLASH boyutu. SECTIONS aynı kalır.
 */
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

_estack = ORIGIN(SRAM) + LENGTH(SRAM);

SECTIONS
{
    .isr_vector : { KEEP(*(.isr_vector)) } > FLASH

    .text :
    {
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    .data :
    {
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM AT> FLASH
    _sidata = LOADADDR(.data);

    .bss :
    {
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > SRAM
}
