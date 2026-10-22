/*
 * main.c — Bölüm 13: değişkenleri ve kodu özel yerlere koymak.
 *
 *   s_boot_count    .noinit : reset'te değeri korunur
 *   s_ccm_buffer    .ccmram : 64 KB'lık CCM RAM'de, 0x1000 0000
 *   led_toggle_ram  .ramfunc: Flash'ta saklanır, açılışta RAM'e kopyalanır, oradan çalışır
 *
 * Yeşil LED, RAM'de çalışan fonksiyonla yanıp söner.
 *
 *   make          placement.elf + placement.map
 *   make syms     sembollerin adresleri
 *   make flash
 */
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

#define NOINIT   __attribute__((section(".noinit")))
#define CCMRAM   __attribute__((section(".ccmram")))
#define RAMFUNC  __attribute__((section(".ramfunc"), noinline))

NOINIT uint32_t s_boot_count;           /* reset'ten sonra eski değer kalır */
CCMRAM uint32_t s_ccm_buffer[1024];     /* 4 KB, CCM'de */
uint32_t s_ram_buffer[16];              /* karşılaştırma için: normal .bss */

RAMFUNC void led_toggle_ram(void)
{
    GPIOD_ODR ^= (1u << 12);            /* ODR12'yi tersle: bu komutlar RAM'den çalışır */
}

static void delay(volatile uint32_t n)
{
    while (n--) {
    }
}

int main(void)
{
    RCC_AHB1ENR |= (1u << 3);                                   /* GPIODEN = 1 */
    GPIOD_MODER = (GPIOD_MODER & ~(3u << 24)) | (1u << 24);      /* MODER12 = 01: çıkış */

    s_boot_count++;
    s_ccm_buffer[0] = s_boot_count;     /* CCM'yi kullan: linker atmasın */
    s_ram_buffer[0] = s_boot_count;

    for (;;) {
        led_toggle_ram();
        delay(500000);
    }
}
