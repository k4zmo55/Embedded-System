/*
 * linker.ld — Bölüm 8 için linker script: Bölüm 5'tekine heap ve stack bölgeleri eklendi.
 *
 *   SRAM (128 KB, 0x2000 0000):
 *     .data | .bss | ._heap (HEAP_SIZE, yukarı büyür) | boşluk | ._stack (STACK_SIZE, aşağı büyür)
 *
 * Heap ve stack için ayrılan alan RAM'e sığmazsa link aşamasında hata verir (ASSERT).
 * Satır satır açıklaması Bölüm 12'de.
 */
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

HEAP_SIZE  = DEFINED(HEAP_SIZE)  ? HEAP_SIZE  : 4K;
STACK_SIZE = DEFINED(STACK_SIZE) ? STACK_SIZE : 4K;

_estack = ORIGIN(SRAM) + LENGTH(SRAM);      /* stack'in tepesi: RAM'in sonu */
_sstack = _estack - STACK_SIZE;             /* stack için ayrılan alanın en alt adresi */

SECTIONS
{
    .isr_vector : { KEEP(*(.isr_vector)) } > FLASH

    .text : { *(.text*) . = ALIGN(4); } > FLASH

    .rodata : { *(.rodata*) . = ALIGN(4); } > FLASH

    /* C kütüphanesinin ARM'a özgü istisna tabloları (newlib bağlanırsa) */
    .ARM.exidx : { *(.ARM.exidx*) } > FLASH

    _sidata = LOADADDR(.data);
    .data :
    {
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM AT> FLASH

    .bss (NOLOAD) :
    {
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > SRAM

    /* Heap: .bss'in hemen arkası. newlib'in malloc'u _sbrk ile buradan bellek ister */
    ._heap (NOLOAD) :
    {
        . = ALIGN(8);
        _sheap = .;
        end = .;                            /* newlib'in beklediği ad */
        . = . + HEAP_SIZE;
        _eheap = .;
    } > SRAM

    ASSERT(_eheap <= _sstack, "RAM yetmiyor: .data + .bss + heap + stack > 128 KB")
}
