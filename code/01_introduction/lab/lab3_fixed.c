/*
 * lab3_fixed.c — Lab 1.3 çözümü. lab3_buggy.c'deki üç hata:
 *   1. GPIOD'nin saati açılmamış (RCC_AHB1ENR bit 3). Saati kapalı çevre birimine
 *      yazılanlar etkisiz kalır.
 *   2. MODER'de her pin 2 bit yer kaplar; PD13'ün alanı bit 27:26'dır. 1u << 13
 *      yanlış alana (MODER6, bit 13) yazar. Doğrusu 1u << (13 * 2).
 *   3. MODER'e '=' ile yazmak diğer 15 pinin modunu da sıfırlar. Önce alanı temizle,
 *      sonra '|=' ile sadece kendi alanını yaz (read-modify-write).
 *
 * Derleme: make lab3_fixed.elf
 */
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

#define LED_ORANGE    13u

static void delay(volatile uint32_t count)
{
    while (count--) {
    }
}

int main(void)
{
    RCC_AHB1ENR |= (1u << 3);                          /* hata 1: saat */
    GPIOD_MODER &= ~(3u << (LED_ORANGE * 2));          /* hata 2 ve 3: doğru alan, */
    GPIOD_MODER |=  (1u << (LED_ORANGE * 2));          /* sadece o alan */

    for (;;) {
        GPIOD_ODR ^= (1u << LED_ORANGE);
        delay(500000);
    }
}
