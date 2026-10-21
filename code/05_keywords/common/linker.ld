/*
 * linker.ld — Bölüm 5 için linker script: .data ve .bss bölümleri eklendi.
 *
 *   .isr_vector, .text, .rodata  -> Flash
 *   .data                        -> RAM'de çalışır (VMA), ilk değerleri Flash'ta (LMA)
 *   .bss                         -> RAM, açılışta sıfırlanır
 *
 * Satır satır açıklaması Bölüm 13'te. Burada değişkenlerin nereye yerleştiğini
 * görebilmek için kullanılıyor.
 */
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

_estack = ORIGIN(SRAM) + LENGTH(SRAM);

SECTIONS
{
    .isr_vector : { KEEP(*(.isr_vector)) } > FLASH

    .text : { *(.text*) . = ALIGN(4); } > FLASH

    .rodata : { *(.rodata*) . = ALIGN(4); } > FLASH

    _sidata = LOADADDR(.data);          /* .data'nın Flash'taki kopyası */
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
}
