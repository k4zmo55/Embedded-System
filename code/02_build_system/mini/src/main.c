/*
 * main.c — Bölüm 2 mini proje: şablondan kurulan "button" projesi.
 *
 * Bir LED yanıp söner. Butona her basışta yanıp sönen LED bir sonrakine geçer:
 * yeşil -> turuncu -> kırmızı -> mavi -> yeşil ...
 * Buton 20 ms'de bir okunur; basış, "önce 0 şimdi 1" geçişiyle algılanır.
 *
 * Derleme: make  veya  cmake -B build -G Ninja --toolchain cmake/arm-none-eabi.cmake && cmake --build build
 */
#include <stdint.h>
#include "led.h"
#include "button.h"

static const uint32_t leds[4] = { LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE };   /* .rodata */

uint32_t current;                       /* .bss: yanıp sönen LED'in sırası, 0'dan başlar */
uint32_t ticks_per_toggle = 12;         /* .data: 12 x 20 ms ~ 250 ms'de bir tersle */

static void delay(volatile uint32_t count)
{
    while (count--) {
        /* bekle */
    }
}

int main(void)
{
    uint32_t prev = 0;
    uint32_t ticks = 0;

    led_init();
    button_init();

    for (;;) {
        uint32_t now = button_pressed();

        if (now && !prev) {             /* basıldığı an: 0 -> 1 */
            led_off(leds[current]);
            current = (current + 1u) % 4u;
            ticks = 0;
        }
        prev = now;

        if (++ticks >= ticks_per_toggle) {
            led_toggle(leds[current]);
            ticks = 0;
        }
        delay(40000);                   /* ~20 ms (16 MHz HSI, -O0) */
    }
}
