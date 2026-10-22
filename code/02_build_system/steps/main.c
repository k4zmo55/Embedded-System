/*
 * main.c — Bölüm 2: make'i denemek için iki kaynak dosyalı LED programı.
 * Yeşil LED'i yakıp söndürür; LED işleri led.c'de.
 *
 * Derleme: make -f Makefile.1   (en basit Makefile)
 *          make -f Makefile.2   (değişkenler ve örüntü kuralı)
 *          make                 (son hâli: build/ klasörü, başlık bağımlılıkları)
 */
#include <stdint.h>
#include "led.h"

static void delay(volatile uint32_t count)
{
    while (count--) {
        /* bekle */
    }
}

int main(void)
{
    led_init();
    for (;;) {
        led_toggle(LED_GREEN);
        delay(500000);
    }
}
