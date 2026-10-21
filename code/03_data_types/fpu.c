/*
 * fpu.c — Cortex-M4F'nin FPU'su sadece tek hassasiyetlidir (float). double
 * işlemleri yazılımla (kütüphane çağrısıyla) yapılır (Bölüm 3.9).
 *
 * Karşılaştırma: make fpu_arm.lst ve iki fonksiyonun komutlarına bak.
 */
float scale_slow(float x)
{
    return x * 0.1;          /* 0.1 bir double sabiti: x double'a çevrilir */
}

float scale_fast(float x)
{
    return x * 0.1f;         /* 0.1f float: tek bir VMUL.F32 */
}

/* Sabit noktalı (Q16.16) çarpma: 64 bitlik ara sonuç gerekir. */
#include <stdint.h>
typedef int32_t q16_16_t;

q16_16_t q16_mul(q16_16_t a, q16_16_t b)
{
    return (q16_16_t)(((int64_t)a * b) >> 16);
}
