/*
 * opt.c — Bölüm 12: optimizasyon seviyeleri ve kullanılmayan kodun atılması.
 *
 *   make sizes    aynı programı -O0, -Og, -O2, -Os ile derleyip boyutları yazar
 *   make gc       -ffunction-sections + --gc-sections ile kullanılmayan fonksiyonu atar
 */
#include <stdint.h>

volatile uint32_t g_sum;

uint32_t checksum(const uint8_t *p, uint32_t n)
{
    uint32_t s = 0;
    for (uint32_t i = 0; i < n; i++) {
        s = (s << 1) ^ p[i];            /* basit bir karıştırma */
    }
    return s;
}

/* Hiçbir yerden çağrılmıyor: --gc-sections ile programdan atılır */
uint32_t unused_helper(uint32_t x)
{
    return x * 2654435761u;
}

int main(void)
{
    static const uint8_t data[16] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    g_sum = checksum(data, sizeof data);
    for (;;) {
    }
}
