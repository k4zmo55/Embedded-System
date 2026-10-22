/*
 * puzzles.c — Mülakatların klasik bit bulmacaları ve testleri (Bölüm 4.7).
 *
 * Her fonksiyonun altında assert'lerle testleri var. Cortex-M4'e özgü sürümleri
 * (CLZ, RBIT komutları) ARM için derlenince kullanılır:  make puzzles_arm.lst
 *
 * Derleme: make puzzles    Çalıştırma: ./puzzles  (bütün testler geçerse "OK")
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

/* 1) Kurulu bit sayısı (popcount), saf yöntem: 32 tur */
unsigned popcount_naive(uint32_t x)
{
    unsigned count = 0;
    while (x) {
        count += x & 1u;
        x >>= 1;
    }
    return count;
}

/* 2) Kernighan yöntemi: x & (x - 1) en düşük 1'i siler; tur sayısı = 1 sayısı */
unsigned popcount_kernighan(uint32_t x)
{
    unsigned count = 0;
    while (x) {
        x &= x - 1u;
        count++;
    }
    return count;
}

/* 3) 2'nin kuvveti mi? Tek bir 1 biti olmalı (0 hariç) */
int is_power_of_two(uint32_t x)
{
    return x != 0u && (x & (x - 1u)) == 0u;
}

/* 4) En düşük kurulu bit: x & -x  (ikiye tümleyen hilesi) */
uint32_t lowest_set_bit(uint32_t x)
{
    return x & (~x + 1u);          /* = x & -x, işaretsizde tanımlı yazım */
}

/* 5) Bitleri ters çevir: bit 0 <-> bit 31 */
uint32_t reverse_bits(uint32_t x)
{
#if defined(__arm__)
    uint32_t r;
    __asm__("rbit %0, %1" : "=r"(r) : "r"(x));   /* Cortex-M3/M4/M7: tek komut */
    return r;
#else
    uint32_t r = 0;
    for (int i = 0; i < 32; i++) {
        r = (r << 1) | (x & 1u);
        x >>= 1;
    }
    return r;
#endif
}

/* 6) Bir byte'ın nibble'larını değiştir: 0xAB -> 0xBA */
uint8_t swap_nibbles(uint8_t b)
{
    return (uint8_t)((b << 4) | (b >> 4));
}

/* 7) Sola döndürme (rotate): dışarı çıkan bitler sağdan girer */
uint32_t rotate_left(uint32_t x, unsigned n)
{
    n &= 31u;                                    /* n = 0 iken x >> 32 olmasın */
    return (x << n) | (x >> ((32u - n) & 31u));
}

/* 8) Eşlik (parity): 1 sayısı tek mi? XOR katlama */
unsigned parity(uint32_t x)
{
    x ^= x >> 16;
    x ^= x >> 8;
    x ^= x >> 4;
    x ^= x >> 2;
    x ^= x >> 1;
    return x & 1u;
}

/* 9) En yüksek kurulu bitin numarası (log2 tabanı). x = 0 için -1 */
int highest_set_bit(uint32_t x)
{
    if (x == 0u) {
        return -1;
    }
#if defined(__GNUC__)
    return 31 - __builtin_clz(x);                /* ARM'da tek CLZ komutu */
#else
    int n = 0;
    while (x >>= 1) {
        n++;
    }
    return n;
#endif
}

/* 10) x'ten büyük veya eşit en küçük 2'nin kuvveti (x > 0, x <= 2^31) */
uint32_t next_power_of_two(uint32_t x)
{
    x--;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    return x + 1u;
}

/* 11) İki sayının işaretleri farklı mı? İşaret bitlerinin XOR'u */
int opposite_signs(int32_t a, int32_t b)
{
    return ((uint32_t)a ^ (uint32_t)b) >> 31;
}

int main(void)
{
    assert(popcount_naive(0) == 0 && popcount_naive(0xFFFFFFFFu) == 32);
    assert(popcount_kernighan(0xA5u) == 4 && popcount_kernighan(0x80000001u) == 2);

    assert(is_power_of_two(1) && is_power_of_two(64) && is_power_of_two(0x80000000u));
    assert(!is_power_of_two(0) && !is_power_of_two(6) && !is_power_of_two(0xFFFFFFFFu));

    assert(lowest_set_bit(0x58u) == 0x08u && lowest_set_bit(0) == 0);

    assert(reverse_bits(0x00000001u) == 0x80000000u);
    assert(reverse_bits(0x0000000Fu) == 0xF0000000u);
    assert(reverse_bits(0x12345678u) == 0x1E6A2C48u);

    assert(swap_nibbles(0xAB) == 0xBA);
    assert(rotate_left(0x80000001u, 1) == 0x00000003u && rotate_left(0x1234u, 0) == 0x1234u);
    assert(parity(0x7u) == 1 && parity(0x3u) == 0);
    assert(highest_set_bit(1) == 0 && highest_set_bit(0x400u) == 10 && highest_set_bit(0) == -1);
    assert(next_power_of_two(5) == 8 && next_power_of_two(64) == 64 && next_power_of_two(1) == 1);
    assert(opposite_signs(-3, 4) && !opposite_signs(-3, -4) && !opposite_signs(0, 7));

    printf("popcount(0xA5)         = %u\n", popcount_kernighan(0xA5u));
    printf("is_power_of_two(48)    = %d\n", is_power_of_two(48));
    printf("lowest_set_bit(0x58)   = 0x%lX\n", (unsigned long)lowest_set_bit(0x58u));
    printf("reverse_bits(0x12345678) = 0x%08lX\n", (unsigned long)reverse_bits(0x12345678u));
    printf("swap_nibbles(0xAB)     = 0x%X\n", swap_nibbles(0xAB));
    printf("rotate_left(0x80000001, 4) = 0x%08lX\n", (unsigned long)rotate_left(0x80000001u, 4));
    printf("parity(0xA5)           = %u\n", parity(0xA5u));
    printf("highest_set_bit(4096)  = %d\n", highest_set_bit(4096u));
    printf("next_power_of_two(300) = %lu\n", (unsigned long)next_power_of_two(300u));
    printf("OK\n");
    return 0;
}
