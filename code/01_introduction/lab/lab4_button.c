/*
 * lab4_button.c — Lab 1.4 çözümü: kullanıcı butonu (B1, PA0) basılıyken mavi LED
 * (LD6, PD15) yanar, bırakılınca söner.
 *
 * Belgelerden bulunanlar:
 *   - UM1472 7.6: B1 → PA0. Şematik: buton PA0'ı VDD'ye çeker, R39 (220 kΩ) aşağı çeker;
 *     yani basılıyken 1, bırakılmışken 0 okunur.
 *   - RM0090 Table 1: GPIOA = 0x4002 0000. RM0090 8.4.5: GPIOx_IDR ofseti 0x10.
 *   - RCC_AHB1ENR bit 0 = GPIOAEN.
 *   - GPIOA_MODER reset değeri 0xA800 0000: MODER0 = 00, PA0 zaten giriş.
 *
 * Derleme: make lab4_button.elf
 */
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOA_IDR     (*(volatile uint32_t *)0x40020010u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

#define BUTTON        0u               /* PA0 */
#define LED_BLUE      15u              /* PD15 */

int main(void)
{
    RCC_AHB1ENR |= (1u << 0) | (1u << 3);          /* GPIOAEN ve GPIODEN */

    GPIOD_MODER &= ~(3u << (LED_BLUE * 2));
    GPIOD_MODER |=  (1u << (LED_BLUE * 2));        /* PD15 çıkış */
    /* PA0 reset'te zaten giriş (MODER0 = 00); dokunmuyoruz. */

    for (;;) {
        if (GPIOA_IDR & (1u << BUTTON)) {          /* IDR0 = 1: basılı */
            GPIOD_ODR |= (1u << LED_BLUE);
        } else {
            GPIOD_ODR &= ~(1u << LED_BLUE);
        }
    }
}
