/*
 * lab2_alternate.c — Lab 1.2 çözümü: yeşil (PD12) ve kırmızı (PD14) LED dönüşümlü yanar.
 *
 * Başta yeşili yakıp kırmızıyı söndürürsek, ikisini aynı anda tersleyerek
 * her zaman biri yanık biri sönük kalır.
 * Derleme: make lab2_alternate.elf
 */
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

#define LED_GREEN     12u
#define LED_RED       14u

static void delay(volatile uint32_t count)
{
    while (count--) {
    }
}

int main(void)
{
    RCC_AHB1ENR |= (1u << 3);                      /* GPIODEN */

    GPIOD_MODER &= ~((3u << (LED_GREEN * 2)) | (3u << (LED_RED * 2)));
    GPIOD_MODER |=  ((1u << (LED_GREEN * 2)) | (1u << (LED_RED * 2)));

    GPIOD_ODR |=  (1u << LED_GREEN);               /* başlangıç: yeşil yanık */
    GPIOD_ODR &= ~(1u << LED_RED);                 /*            kırmızı sönük */

    for (;;) {
        GPIOD_ODR ^= (1u << LED_GREEN) | (1u << LED_RED);   /* ikisini birlikte tersle */
        delay(500000);
    }
}
