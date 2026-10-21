/*
 * sections.c — Değişkenler bellekte nereye yerleşir? (Bölüm 5.1)
 *
 * Her değişkenin yanında hangi bölüme (section) gitmesi beklendiği yazıyor.
 * make ile derleyip nm ve size çıktısından doğrula. Kart gerekmez.
 */
#include <stdint.h>

uint32_t        boot_count = 7;              /* .data   : ilk değerli global      */
uint32_t        error_count;                 /* .bss    : ilk değersiz global     */
uint32_t        zero_init = 0;               /* .bss    : 0 ile başlayan global   */
const uint8_t   crc_table[256] = { 1, 2 };   /* .rodata : const dizi (Flash)      */
const char     *banner = "STM32F407";        /* .data   : işaretçi değişken (RAM),
                                                .rodata : gösterdiği metin (Flash) */
static uint16_t file_local = 3;              /* .data   : static global (iç bağlantı) */

uint32_t next_id(void)                       /* .text   : kod                     */
{
    static uint32_t id;                      /* .bss    : fonksiyon içi static     */
    uint32_t step = 1;                       /* stack (veya register)              */
    id += step;
    return id + file_local;
}

int main(void)
{
    uint32_t local[4];                       /* stack                              */
    for (uint32_t i = 0; i < 4u; i++) {
        local[i] = next_id() + boot_count + crc_table[i];
    }
    error_count = local[3] + (uint32_t)banner[0] + zero_init;
    for (;;) {
    }
}
