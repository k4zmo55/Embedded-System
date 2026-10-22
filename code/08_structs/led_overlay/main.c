/*
 * main.c — Bölüm 8 mini projesi (2): kendi stm32f407xx.h başlığımızla LED sürücüsü.
 *
 * Dört LED (PD12 yeşil, PD13 turuncu, PD14 kırmızı, PD15 mavi) sırayla yanar.
 * Register'lara artık adres makrolarıyla değil, struct overlay ile erişiliyor.
 *
 *   make            led_overlay.elf
 *   make flash      karta yükler
 */
#include <stdint.h>
#include "../../drivers/stm32f407xx.h"

typedef struct {
    GPIO_TypeDef *port;
    uint8_t       pin;
} led_t;

/* Flash'ta duran LED tablosu: port ve pin bir arada */
static const led_t leds[] = {
    { GPIOD, 12 }, { GPIOD, 13 }, { GPIOD, 14 }, { GPIOD, 15 },
};

#define NUM_LEDS (sizeof(leds) / sizeof(leds[0]))

static void led_init(const led_t *led)
{
    led->port->MODER = (led->port->MODER & ~GPIO_MODER_Msk(led->pin))
                     | (GPIO_MODER_OUTPUT << GPIO_MODER_Pos(led->pin));
}

static void led_write(const led_t *led, int on)
{
    led->port->BSRR = on ? GPIO_BSRR_BS(led->pin) : GPIO_BSRR_BR(led->pin);
}

static void delay(volatile uint32_t n)
{
    while (n--) {
    }
}

int main(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;      /* GPIOD saati */
    (void)RCC->AHB1ENR;                           /* saat açıldıktan sonra kısa bekleme (ES0182 2.2.13) */

    for (uint32_t i = 0; i < NUM_LEDS; i++) {
        led_init(&leds[i]);
    }

    for (;;) {
        for (uint32_t i = 0; i < NUM_LEDS; i++) {
            led_write(&leds[i], 1);
            delay(400000u);                       /* 16 MHz'de yaklaşık 0,15 s */
            led_write(&leds[i], 0);
        }
    }
}
