/*
 * main.c — Bölüm 13: C kütüphanesini (newlib) projeye eklemek.
 *
 * snprintf ile bir metin hazırlar. Metni gönderecek UART henüz yok (Bölüm 22);
 * sonucu GDB ile "print g_text" komutuyla görebilirsin.
 *
 *   make sizes    tam newlib ve newlib-nano ile derleyip boyutları karşılaştırır
 */
#include <stdio.h>
#include <stdint.h>

char g_text[48];
volatile int g_len;

int main(void)
{
    uint32_t boot = 3u;
    int32_t  temp = -12;

    g_len = snprintf(g_text, sizeof g_text, "boot=%lu temp=%ld C",
                     (unsigned long)boot, (long)temp);
    for (;;) {
    }
}
