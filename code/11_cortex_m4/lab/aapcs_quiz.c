/*
 * aapcs_quiz.c — Lab 11.2: Her argüman hangi register'da veya stack'in neresinde?
 *
 * Önce tahmin et, sonra çağıranın koduna bak:
 *   make aapcs_quiz.lst         (-mfloat-abi=soft)
 *   make aapcs_quiz_hard.lst    (-mfloat-abi=hard: float argümanlar S register'larında)
 */
#include <stdint.h>

#define NOINLINE __attribute__((noinline))

NOINLINE int32_t q1(int8_t a, int64_t b, int32_t c, int32_t d)
{
    return a + (int32_t)b + c + d;
}

NOINLINE float q2(float x, int32_t n, float y)
{
    return x * (float)n + y;
}

struct pair { int16_t lo, hi; };          /* 4 byte: tek register'a sığar */

NOINLINE int32_t q3(struct pair p, int32_t k)
{
    return (p.lo + p.hi) * k;
}

int32_t quiz_caller(void)
{
    struct pair p = { 3, 4 };
    return q1(-1, 0x100000002LL, 5, 6) + (int32_t)q2(1.5f, 2, 0.25f) + q3(p, 10);
}
