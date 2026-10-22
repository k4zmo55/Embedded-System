/*
 * aapcs.c — AAPCS çağrı kuralı: argümanlar, dönüş değeri, korunan register'lar (Bölüm 10.8).
 *
 * Sadece ARM için derlenir:  make aapcs.lst
 * noinline: her fonksiyon gerçekten çağrılsın, argüman aktarımı listede görünsün.
 */
#include <stdint.h>

#define NOINLINE __attribute__((noinline))

/* Dört argüman: R0..R3 */
NOINLINE int32_t add4(int32_t a, int32_t b, int32_t c, int32_t d)
{
    return a + b + c + d;
}

/* Beşinci ve altıncı argüman: stack'te */
NOINLINE int32_t add6(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f)
{
    return a + b + c + d + e + f;
}

/* 64 bitlik dönüş değeri: R0 (alt) ve R1 (üst) */
NOINLINE uint64_t mul64(uint32_t a, uint32_t b)
{
    return (uint64_t)a * b;
}

/* 64 bitlik argüman çift numaralı register çiftine hizalanır: a R0, b R2:R3 (R1 boş) */
NOINLINE int64_t mix(int32_t a, int64_t b)
{
    return a + b;
}

struct vec3 { int32_t x, y, z; };

/* 4 byte'tan büyük yapı dönüşü: çağıran yer ayırır, adresi gizli argüman olarak R0'da */
NOINLINE struct vec3 make_vec(int32_t x, int32_t y, int32_t z)
{
    struct vec3 v = { x, y, z };
    return v;
}

extern void sink(int32_t v);

/* Çağrılar arasında yaşayan değerler: korunan (callee-saved) R4..R11'e konur */
NOINLINE int32_t keep_alive(int32_t a, int32_t b)
{
    int32_t s = a * b;
    sink(a);                  /* R0..R3, R12 bu çağrıda bozulabilir */
    sink(b);
    return s + a + b;         /* a, b, s çağrılardan sonra hâlâ lazım */
}

int32_t caller(void)
{
    struct vec3 v = make_vec(1, 2, 3);
    return add4(1, 2, 3, 4) + add6(1, 2, 3, 4, 5, 6) + (int32_t)mul64(7, 8)
         + (int32_t)mix(1, 2) + v.z + keep_alive(5, 6);
}
