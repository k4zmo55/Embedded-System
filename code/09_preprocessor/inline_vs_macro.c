/*
 * inline_vs_macro.c — Makro ile static inline fonksiyonun karşılaştırması (Bölüm 9.6).
 *
 *   make inline_vs_macro.lst     Cortex-M4 -O2: ikisi de aynı koda dönüşür
 *   make inline_warn             inline fonksiyonun tip denetimi uyarı veriyor, makronunki vermiyor
 */
#include <stdint.h>

#define MIN_MACRO(a, b)   ((a) < (b) ? (a) : (b))

static inline uint32_t min_u32(uint32_t a, uint32_t b)
{
    return (a < b) ? a : b;
}

uint32_t clamp_macro(uint32_t adc)
{
    return MIN_MACRO(adc, 4000u);
}

uint32_t clamp_inline(uint32_t adc)
{
    return min_u32(adc, 4000u);
}

#ifdef SHOW_WARN
/* İşaretli bir değeri işaretsiz fonksiyona vermek: -Wsign-conversion yakalar */
uint32_t clamp_signed(int32_t offset)
{
    return min_u32(offset, 100u);
}

int32_t clamp_signed_macro(int32_t offset)
{
    return MIN_MACRO(offset, 100);       /* tipler makroda serbest: uyarı yok */
}
#endif
