/*
 * port_host.c — port.h'nin bilgisayar gerçeklemesi: LED'ler ekrana yazılır,
 * bekleme yapılmaz (sadece toplam süre sayılır).
 */
#include <stdio.h>
#include "port.h"

static bool s_led[LED_COUNT];
static const char *const pin[LED_COUNT] = { "PD12 yeşil", "PD13 turuncu", "PD14 kırmızı", "PD15 mavi" };
static uint32_t s_elapsed_ms;

void port_led_set(enum led led, bool on)
{
    if (s_led[led] != on) {
        printf("    [%s %s]  t=%u ms\n", pin[led], on ? "YANDI" : "söndü", (unsigned)s_elapsed_ms);
    }
    s_led[led] = on;
}

bool port_led_get(enum led led)
{
    return s_led[led];
}

void port_delay_ms(uint32_t ms)
{
    s_elapsed_ms += ms;
}

void port_puts(const char *s)
{
    fputs(s, stdout);
}
