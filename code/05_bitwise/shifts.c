/*
 * shifts.c — Kaydırma işlemlerinin tuzakları (Bölüm 4.5).
 *
 *   1) 1 << 31     : işaretli int'te tanımsız; 1u << 31 tanımlı
 *   2) x << 32     : tip genişliği kadar kaydırma tanımsız
 *   3) uint8_t'yi 24 bit sola kaydırmak: önce int'e terfi eder, taşabilir
 *   4) negatif sayıyı sağa kaydırmak: sonuç uygulamaya bağlı (GCC: aritmetik)
 *   5) mantıksal işleç ile bit işlecini karıştırmak
 *
 * Derleme: make shifts       UBSan ile: make shifts-san
 */
#include <stdio.h>
#include <stdint.h>

/* noinline + volatile: derleyici sonuçları önceden hesaplamasın */
static volatile unsigned n31 = 31, n32 = 32;

int main(void)
{
    /* 1) */
    uint32_t good = 1u << n31;
    printf("1) 1u << 31          = 0x%08lX\n", (unsigned long)good);

    /* 3) uint8_t terfisi */
    volatile uint8_t b = 0x80;
    uint32_t ok = (uint32_t)b << 24;         /* doğru: önce uint32_t'ye çevir */
    printf("3) (uint32_t)b << 24 = 0x%08lX\n", (unsigned long)ok);

    /* 4) negatif sağa kaydırma: GCC'de işaret biti kopyalanır */
    volatile int32_t neg = -16;
    printf("4) -16 >> 2          = %ld (aritmetik kaydirma)\n", (long)(neg >> 2));
    printf("   (uint32_t)-16 >> 2 = 0x%08lX (mantiksal kaydirma)\n",
           (unsigned long)((uint32_t)neg >> 2));

    /* 5) & ile && farkı */
    unsigned flags = 0x2;                    /* bit 1 kurulu */
    printf("5) flags & 0x1  = %u,  flags && 0x1 = %d\n", flags & 0x1u, flags && 0x1);
    printf("   flags & 0x2  = %u,  !flags      = %d,  ~flags = 0x%X\n",
           flags & 0x2u, !flags, ~flags);

#ifdef SHOW_UB
    /* UBSan ile derlenince program burada durur */
    uint32_t bad1 = 1 << n31;                /* 1) işaretli taşma */
    uint32_t bad2 = 1u << n32;               /* 2) genişlik kadar kaydırma */
    uint32_t bad3 = b << 24;                 /* 3) int'te 0x80 << 24 taşar */
    printf("%lu %lu %lu\n", (unsigned long)bad1, (unsigned long)bad2, (unsigned long)bad3);
#endif
    return 0;
}
