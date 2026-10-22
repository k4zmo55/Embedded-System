/*
 * linker.ld — STM32F407VG için linker script (Bölüm 2).
 *
 *   Flash: 1 MB,   0x0800 0000'dan başlar  (DS8626 bellek haritası)
 *   SRAM : 128 KB, 0x2000 0000'dan başlar  (SRAM1 112 KB + SRAM2 16 KB)
 *
 *   .isr_vector, .text, .rodata -> Flash
 *   .data -> RAM'de yaşar, ilk değerleri Flash'ta saklanır (AT> FLASH)
 *   .bss  -> RAM, açılışta sıfırlanır
 */
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

_estack = ORIGIN(SRAM) + LENGTH(SRAM);      /* stack'in tepesi: RAM'in sonu */

SECTIONS
{
    .isr_vector :                           /* vektör tablosu: Flash'ın en başı */
    {
        KEEP(*(.isr_vector))
    } > FLASH

    .text :                                 /* kod ve sabitler */
    {
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    .data :                                 /* ilk değerli global değişkenler */
    {
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM AT> FLASH
    _sidata = LOADADDR(.data);              /* ilk değerlerin Flash'taki adresi */

    .bss :                                  /* ilk değersiz global değişkenler */
    {
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > SRAM
}
