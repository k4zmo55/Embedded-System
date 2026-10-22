/*
 * main.c — proje şablonunun örnek uygulaması (Bölüm 2).
 *
 * startup.c'nin işini yapıp yapmadığını kendisi kontrol eder:
 *   - delay_count ilk değerli bir global: .data'dadır, Reset_Handler Flash'tan kopyalamalı
 *   - toggle_count ilk değersiz bir global: .bss'tedir, Reset_Handler sıfırlamalı
 * İkisi de doğruysa yeşil LED yanıp söner; değilse kırmızı LED sürekli yanar.
 *
 * Derleme: make            (Makefile)
 *          cmake -B build -G Ninja --toolchain cmake/arm-none-eabi.cmake && cmake --build build
 */
#include <stdint.h>
#include "led.h"

uint32_t delay_count = 500000;          /* .data */
uint32_t toggle_count;                  /* .bss  */

static void delay(volatile uint32_t count)
{
    while (count--) {
        /* bekle */
    }
}

int main(void)
{
    led_init();

    if (delay_count != 500000u || toggle_count != 0u) {
        led_on(LED_RED);                /* startup .data/.bss'i hazırlamamış */
        for (;;) {
        }
    }

    for (;;) {
        led_toggle(LED_GREEN);
        toggle_count++;
        delay(delay_count);
    }
}
