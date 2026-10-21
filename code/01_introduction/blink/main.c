/*
 * main.c — HAL kullanmadan, register'lara doğrudan yazarak yeşil LED'i (LD4, PD12)
 * yakıp söndürür. Bölüm 1'in ilk programı.
 *
 * Kullanılan üç register (RM0090):
 *   RCC_AHB1ENR  0x4002 3830   çevre birimi saatleri; bit 3 = GPIODEN
 *   GPIOD_MODER  0x4002 0C00   pin modları; PD12 için bit 25:24
 *   GPIOD_ODR    0x4002 0C14   çıkış değerleri; PD12 için bit 12
 *
 * Derleme: make        Karta yükleme: make flash
 */
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

#define LED_GREEN     12u              /* LD4 yeşil LED, PD12'ye bağlı (UM1472) */

static void delay(volatile uint32_t count)
{
    while (count--) {
        /* bekle: volatile, derleyicinin döngüyü silmesini engeller */
    }
}

int main(void)
{
    RCC_AHB1ENR |= (1u << 3);                      /* GPIODEN = 1: D portunun saatini aç */

    GPIOD_MODER &= ~(3u << (LED_GREEN * 2));       /* MODER12[1:0] = 00 (temizle) */
    GPIOD_MODER |=  (1u << (LED_GREEN * 2));       /* MODER12[1:0] = 01: genel amaçlı çıkış */

    for (;;) {
        GPIOD_ODR ^= (1u << LED_GREEN);            /* ODR12'yi tersle: LED yan/sön */
        delay(500000);
    }
}
