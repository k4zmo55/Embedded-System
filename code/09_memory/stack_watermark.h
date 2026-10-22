/*
 * stack_watermark.h — Stack boyama (stack painting) ile en yüksek kullanımı ölçmek (Bölüm 8.3).
 *
 * Fikir: stack bölgesini bilinen bir desenle doldur. Program bir süre çalıştıktan sonra
 * desenin hâlâ bozulmamış olduğu yeri bul: o noktanın üstü hiç kullanılmamış demektir.
 * Stack aşağı büyüdüğü için tarama bölgenin en alt adresinden başlar.
 */
#ifndef STACK_WATERMARK_H
#define STACK_WATERMARK_H

#include <stdint.h>
#include <stddef.h>

#define STACK_PAINT_PATTERN 0xC5C5C5C5u

/* [bottom, top) aralığını desenle doldurur (top hariç) */
void stack_paint(uint32_t *bottom, uint32_t *top);

/* Bölgenin şimdiye kadar kullanılan en büyük kısmı, byte cinsinden */
size_t stack_high_water(const uint32_t *bottom, const uint32_t *top);

#endif
