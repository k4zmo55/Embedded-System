/*
 * linker.ld — STM32F407VG için tam linker script (Bölüm 13).
 *
 * code/platform/: Bölüm 14'ten itibaren bütün kart projelerinin ortak dosyası.
 * Bölüm 13'teki code/13_linker_startup/common/ ile aynı.
 *
 * Bölüm 2'deki şablona göre eklenenler:
 *   .ramfunc   RAM'de çalışacak fonksiyonlar: .data'nın içinde, startup onları da kopyalar
 *   .noinit    reset'te sıfırlanmayan ve kopyalanmayan RAM değişkenleri
 *   .ccmram    64 KB'lık CCM RAM'e konan veriler (sadece işlemci erişir, DMA erişemez)
 *   heap       C kütüphanesinin malloc'u için (end, _sheap, _eheap)
 *   ASSERT     stack için en az STACK_MIN byte kalmalı
 */
ENTRY(Reset_Handler)

MEMORY
{
    FLASH  (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    SRAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
    CCMRAM (rw)  : ORIGIN = 0x10000000, LENGTH = 64K
}

_estack   = ORIGIN(SRAM) + LENGTH(SRAM);    /* stack'in tepesi: RAM'in sonu */
HEAP_SIZE = DEFINED(HEAP_SIZE) ? HEAP_SIZE : 0;
STACK_MIN = 4K;

SECTIONS
{
    .isr_vector :
    {
        KEEP(*(.isr_vector))
    } > FLASH

    .text :
    {
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    /* C kütüphanesinin ARM'a özgü tabloları (newlib bağlanırsa) */
    .ARM.exidx : { *(.ARM.exidx*) } > FLASH

    .data :
    {
        _sdata = .;
        *(.data*)
        *(.ramfunc*)                        /* RAM'de çalışacak kod: .data ile birlikte kopyalanır */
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

    .noinit (NOLOAD) :                      /* NOLOAD: Flash'ta yok, startup dokunmaz */
    {
        *(.noinit*)
        . = ALIGN(4);
    } > SRAM

    ._heap (NOLOAD) :
    {
        . = ALIGN(8);
        _sheap = .;
        end = .;                            /* newlib'in _sbrk'i heap'in başını bu adla arar */
        . = . + HEAP_SIZE;
        _eheap = .;
    } > SRAM

    .ccmram (NOLOAD) :                      /* CCM: startup sıfırlamaz, ilk değeri program verir */
    {
        *(.ccmram*)
        . = ALIGN(4);
    } > CCMRAM

    ASSERT(_eheap + STACK_MIN <= _estack, "RAM yetmiyor: stack icin 4 KB kalmadi")
}
