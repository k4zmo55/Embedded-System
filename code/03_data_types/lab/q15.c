/*
 * q15.c — Lab 3.5 çözümü: Q15 sabit noktalı aritmetik.
 *
 * Q15: int16_t içinde [-1, 1) aralığındaki bir sayı; değer = ham / 32768.
 * FPU'su olmayan çekirdeklerde (Cortex-M0/M3) ve DSP kodunda yaygındır.
 *
 * Derleme: make q15   Çalıştırma: ./q15
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

typedef int16_t q15_t;

#define Q15_ONE_MINUS_LSB  32767       /* 0.999969... */

/* float -> Q15, doymalı (saturating): aralık dışındaki değerler kırpılır. */
q15_t q15_from_float(float x)
{
    float scaled = x * 32768.0f;
    if (scaled >= 32767.0f) {
        return INT16_MAX;
    }
    if (scaled <= -32768.0f) {
        return INT16_MIN;
    }
    return (q15_t)(scaled + (scaled >= 0.0f ? 0.5f : -0.5f));   /* en yakına yuvarla */
}

float q15_to_float(q15_t q)
{
    return (float)q / 32768.0f;
}

/* Q15 * Q15 = Q30 (32 bit); 15 bit sağa kaydırınca tekrar Q15.
   Tek taşma durumu -1 * -1 = +1'dir; Q15'te +1 yoktur, doyurulur. */
q15_t q15_mul(q15_t a, q15_t b)
{
    int32_t p = ((int32_t)a * b) >> 15;
    if (p > INT16_MAX) {
        p = INT16_MAX;
    }
    return (q15_t)p;
}

/* Doymalı toplama: 0.75 + 0.75 = 1.5 değil, 0.99997 */
q15_t q15_add(q15_t a, q15_t b)
{
    int32_t s = (int32_t)a + b;
    if (s > INT16_MAX) {
        s = INT16_MAX;
    } else if (s < INT16_MIN) {
        s = INT16_MIN;
    }
    return (q15_t)s;
}

int main(void)
{
    q15_t half = q15_from_float(0.5f);
    q15_t quarter = q15_from_float(-0.25f);

    assert(half == 16384);
    assert(quarter == -8192);
    assert(q15_mul(half, half) == 8192);                 /* 0.5 * 0.5 = 0.25 */
    assert(q15_mul(half, quarter) == -4096);             /* -0.125 */
    assert(q15_mul(INT16_MIN, INT16_MIN) == INT16_MAX);  /* -1 * -1 doyar */
    assert(q15_add(q15_from_float(0.75f), q15_from_float(0.75f)) == INT16_MAX);
    assert(q15_from_float(2.0f) == INT16_MAX);

    printf("0.5 * -0.25 = %f (Q15 ham: %d)\n",
           (double)q15_to_float(q15_mul(half, quarter)), q15_mul(half, quarter));
    printf("OK\n");
    return 0;
}
