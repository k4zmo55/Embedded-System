/*
 * warn_fixed.c — Lab 12.3 çözümü: opt/warn.c'nin üç uyarısı düzeltildi.
 *
 *   make warn_fixed    -Werror ile uyarısız derlenmeli
 */
#include <stdint.h>

static uint32_t count;

uint8_t to_percent(uint32_t raw)
{
    return (uint8_t)(raw * 100u / 4095u);   /* sonuç 0..100: kırpmanın bilinçli olduğu açık */
}

uint32_t add_count(uint32_t n)
{
    uint32_t next = n + 1u;                 /* farklı ad: gölgeleme yok */
    return next;
}

float scale(float x)
{
    return x * 0.5f;                        /* f soneki: hesap float'ta, tek FPU komutu */
}

uint32_t get_count(void)
{
    return count;
}
