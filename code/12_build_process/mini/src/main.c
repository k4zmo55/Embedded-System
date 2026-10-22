/*
 * main.c — Bölüm 12 mini proje: şablonun uygulaması + debug göstergesi.
 *
 * Debug derlemede (-DDEBUG) turuncu LED de yanar: karttaki programın hangi
 * yapılandırmayla derlendiği bir bakışta görülür.
 *
 * startup.c'nin işini yapıp yapmadığını kendisi kontrol eder:
 *   - delay_count ilk değerli bir global: .data'dadır, Reset_Handler Flash'tan kopyalamalı
 *   - toggle_count ilk değersiz bir global: .bss'tedir, Reset_Handler sıfırlamalı
 * İkisi de doğruysa yeşil LED yanıp söner; değilse kırmızı LED sürekli yanar.
 *
 * Derleme: make  veya  make MODE=release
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
#ifdef DEBUG
    led_on(LED_ORANGE);                 /* debug derleme göstergesi */
#endif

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
