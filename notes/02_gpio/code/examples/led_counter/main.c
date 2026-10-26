/*
 * led_counter/main.c — Proje 1: dört LED'de 4 bitlik sayaç (notes/02_gpio/02_gpio.md)
 *
 * Mavi butona her basışta sayaç bir artar ve PD12..PD15'e TEK bir BSRR yazmasıyla
 * yazılır (gpio_write_group). Dört LED aynı anda değişir; ara durum hiç görünmez.
 *   PD12 yeşil = bit 0, PD13 turuncu = bit 1, PD14 kırmızı = bit 2, PD15 mavi = bit 3
 * Buton kitabın debounce sürücüsüyle süzülür (her ~1 ms bir okuma).
 *
 * Derleme (notes/02_gpio/code içinde):  mingw32-make led_counter.elf
 */
#include "board.h"
#include "debounce.h"
#include "gpio_helper.h"

#define LED_PINS   (GPIO_PIN(12) | GPIO_PIN(13) | GPIO_PIN(14) | GPIO_PIN(15))
#define LED_SHIFT  12u

volatile uint32_t count;                                    /* GDB: p count */

static void delay_about_1ms(void)
{
    for (volatile uint32_t i = 0; i < 4000u; i++) { }       /* HSI 16 MHz'de ~1 ms */
}

int main(void)
{
    const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };
    const gpio_config_t in  = { .mode = GPIO_MODE_INPUT };  /* kartta 220 kΩ aşağı çekme var */
    debounce_t btn;

    gpio_init_many(GPIOD, LED_PINS, &out);                  /* 4 pin, register başına tek RMW */
    gpio_init(BUTTON_USER, &in);
    debounce_init(&btn, 20u, 0);

    for (;;) {
        if (debounce_update(&btn, gpio_read(BUTTON_USER)) == DEBOUNCE_PRESSED) {
            count = (count + 1u) & 0xFu;
            gpio_write_group(GPIOD, LED_PINS, (uint16_t)(count << LED_SHIFT));
        }
        delay_about_1ms();
    }
}
