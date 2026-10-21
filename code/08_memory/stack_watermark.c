/*
 * stack_watermark.c — Stack boyama ve en yüksek su seviyesi (Bölüm 8.3).
 */
#include "stack_watermark.h"

void stack_paint(uint32_t *bottom, uint32_t *top)
{
    for (volatile uint32_t *p = bottom; p < top; p++) {
        *p = STACK_PAINT_PATTERN;
    }
}

size_t stack_high_water(const uint32_t *bottom, const uint32_t *top)
{
    const volatile uint32_t *p = bottom;
    while (p < top && *p == STACK_PAINT_PATTERN) {   /* alttan yukarı: bozulmamış kelimeler */
        p++;
    }
    return (size_t)(top - (const uint32_t *)p) * sizeof(uint32_t);
}
