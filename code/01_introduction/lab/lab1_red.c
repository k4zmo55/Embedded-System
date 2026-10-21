/*
 * lab1_red.c — Lab 1.1 çözümü: kırmızı LED'i (LD5, PD14) yakıp söndür.
 *
 * Değişen tek şey pin numarası: MODER14 = bit 29:28, ODR14 = bit 14.
 * Derleme: make lab1_red.elf
 */
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

#define LED_RED       14u              /* LD5, PD14 */

static void delay(volatile uint32_t count)
{
    while (count--) {
    }
}

int main(void)
{
    RCC_AHB1ENR |= (1u << 3);                      /* GPIODEN */
    GPIOD_MODER &= ~(3u << (LED_RED * 2));         /* MODER14 = 00 */
    GPIOD_MODER |=  (1u << (LED_RED * 2));         /* MODER14 = 01: çıkış */

    for (;;) {
        GPIOD_ODR ^= (1u << LED_RED);
        delay(500000);
    }
}
