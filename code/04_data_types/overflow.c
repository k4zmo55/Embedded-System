/*
 * overflow.c — İşaretsiz sarma (wrap-around) tanımlıdır, işaretli taşma tanımsızdır
 * (Bölüm 3.3). Aynı program -O0 ve -O2 ile farklı sonuç verebilir.
 *
 * Derleme: make overflow-O0 overflow-O2
 */
#include <stdio.h>
#include <stdint.h>
#include <limits.h>

/* noinline: derleyici fonksiyonu main'e gömüp sonucu önceden hesaplamasın */
__attribute__((noinline)) int will_grow(int x)
{
    int next = x + 1;              /* x = INT_MAX iken tanımsız davranış */
    return next > x;
}

__attribute__((noinline)) int will_grow_u(unsigned int x)
{
    return x + 1u > x;             /* x = UINT_MAX iken x + 1 = 0: tanımlı */
}

int main(void)
{
    uint8_t c = 255;
    c++;                           /* 255 + 1 = 256 mod 256 = 0 */
    printf("uint8_t 255 + 1      = %u\n", c);

    uint32_t t = 0u - 1u;          /* 0 - 1 = 2^32 - 1 */
    printf("uint32_t 0 - 1       = %lu (0x%lX)\n", (unsigned long)t, (unsigned long)t);

    printf("will_grow(INT_MAX)   = %d\n", will_grow(INT_MAX));
    printf("will_grow_u(UINT_MAX)= %d\n", will_grow_u(UINT_MAX));
    return 0;
}
