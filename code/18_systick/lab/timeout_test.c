/*
 * timeout_test.c — Lab 18.2 çözümü: zaman aşımı karşılaştırmasının sayaç taşmasındaki davranışı.
 *
 * 32 bitlik ms sayacı 2^32 ms = 49,7 günde bir taşar (0xFFFFFFFF -> 0). İki yazım:
 *   doğru:  (uint32_t)(now - start) >= timeout     işaretsiz çıkarma "geçen süre"yi verir
 *   yanlış: now >= start + timeout                 start + timeout taşar, karşılaştırma bozulur
 * start taşmadan hemen önce alınır, timeout 500 ms; now taşmanın iki yanında gezdirilir.
 *
 *   make timeout_test
 *   ./timeout_test
 */
#include <stdint.h>
#include <stdio.h>

static int right(uint32_t now, uint32_t start, uint32_t timeout)
{
    return (uint32_t)(now - start) >= timeout;
}

static int wrong(uint32_t now, uint32_t start, uint32_t timeout)
{
    return now >= start + timeout;
}

int main(void)
{
    const uint32_t start = 0xFFFFFF00u;         /* taşmaya 256 ms var */
    const uint32_t timeout = 500u;
    const uint32_t steps[] = { 0u, 100u, 255u, 256u, 400u, 499u, 500u, 800u };
    int fails = 0;

    printf("start = 0x%08lX, timeout = %lu ms\n", (unsigned long)start, (unsigned long)timeout);
    printf("geçen   now          now-start   doğru  yanlış\n");
    for (size_t i = 0; i < sizeof steps / sizeof steps[0]; i++) {
        uint32_t now = start + steps[i];        /* işaretsiz toplama: taşar */
        int r = right(now, start, timeout);
        int w = wrong(now, start, timeout);
        int expect = steps[i] >= timeout;
        fails += (r != expect);
        printf("%5lu   0x%08lX   %9lu   %5s  %6s%s\n", (unsigned long)steps[i],
               (unsigned long)now, (unsigned long)(uint32_t)(now - start),
               r ? "doldu" : "-", w ? "doldu" : "-",
               w != expect ? "   <-- yanlış sonuç" : "");
    }
    printf("%s\n", fails ? "BAŞARISIZ" : "Doğru yazım her durumda geçti.");
    return fails != 0;
}
