/*
 * main.c — Bölüm 12: yeşil LED'i (PD12) üç yolla sürmek ve bit-banding.
 *
 *   1) GPIOD_ODR'ye oku-değiştir-yaz      (3 komut, atomik değil)
 *   2) GPIOD_BSRR'ye tek yazma            (atomik)
 *   3) ODR'nin bit 12'sinin bit-band alias adresine tek yazma (atomik)
 *
 * Kartta yeşil LED bit-band yoluyla yanıp söner.
 *
 *   make          bitband.elf
 *   make lst      bitband.lst (üç fonksiyonun komutları)
 *   make flash
 */
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)
#define GPIOD_BSRR    (*(volatile uint32_t *)0x40020C18u)

/* Çevre birimi bit-band bölgesi 0x4000 0000, alias bölgesi 0x4200 0000 (PM0214 2.2.5) */
#define PERIPH_BB_BASE    0x40000000u
#define PERIPH_BB_ALIAS   0x42000000u
#define BITBAND_PERIPH(addr, bit) \
    (*(volatile uint32_t *)(PERIPH_BB_ALIAS + (((addr) - PERIPH_BB_BASE) * 32u) + ((bit) * 4u)))

#define PD12_BB   BITBAND_PERIPH(0x40020C14u, 12u)    /* = 0x424182B0 */

void led_on_odr(void)
{
    GPIOD_ODR |= (1u << 12);            /* oku, bit 12'yi kur, yaz */
}

void led_on_bsrr(void)
{
    GPIOD_BSRR = (1u << 12);            /* BS12 = 1 */
}

void led_on_bitband(void)
{
    PD12_BB = 1u;                       /* ODR12 = 1, tek yazma */
}

static void delay(volatile uint32_t n)
{
    while (n--) {
    }
}

int main(void)
{
    RCC_AHB1ENR |= (1u << 3);                       /* GPIODEN = 1 */
    GPIOD_MODER = (GPIOD_MODER & ~(3u << 24)) | (1u << 24);   /* MODER12 = 01: çıkış */

    for (;;) {
        led_on_bitband();
        delay(500000);
        PD12_BB = 0u;                                /* ODR12 = 0 */
        delay(500000);
    }
}
