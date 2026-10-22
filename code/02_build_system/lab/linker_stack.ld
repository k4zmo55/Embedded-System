/*
 * linker_stack.ld — Lab 2.4 çözümü: şablonun linker script'i + stack payı kontrolü.
 *
 * Stack RAM'in sonundan aşağı doğru büyür, .bss'in bittiği yere kadar inebilir.
 * Global değişkenler RAM'i doldurup stack'e STACK_MIN'den az yer bırakırsa
 * bağlama hata verir; program karta hiç yüklenmez.
 *
 * Deneme (template/ klasöründe):
 *   arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -nostdlib -Iinc -T ../lab/linker_stack.ld \
 *       src/main.c src/led.c startup.c ../lab/big_array.c -o big.elf
 */
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

_estack   = ORIGIN(SRAM) + LENGTH(SRAM);
STACK_MIN = 4K;                             /* stack için en az bu kadar yer kalmalı */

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

    ASSERT(_ebss + STACK_MIN <= _estack, "RAM yetmiyor: stack icin 4 KB kalmadi")
}
