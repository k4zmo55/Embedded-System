/*
 * sign_extend.c — Lab 3.3 çözümü: N bitlik ikiye tümleyen bir değeri 32 bitlik
 * işaretli sayıya genişletmek ve iki byte'tan işaretli 16 bit oluşturmak.
 *
 * Birçok sensör 10, 12, 14 veya 20 bitlik ikiye tümleyen veri üretir.
 *
 * Derleme: make sign_extend   Çalıştırma: ./sign_extend (bütün testler geçerse "OK")
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

/* bits: 1..32 arası. Önce değeri bits genişliğine kırp, sonra işaret bitine bak. */
int32_t sign_extend(uint32_t value, unsigned bits)
{
    uint32_t mask = (bits == 32u) ? 0xFFFFFFFFu : ((1u << bits) - 1u);
    uint32_t sign = 1u << (bits - 1u);

    value &= mask;
    /* (value XOR sign) - sign: işaret biti 1 ise sonuç negatif olur.
       Uyarı: uint32_t'den int32_t'ye çevirme büyük değerlerde
       C11'de "implementation-defined"dır; GCC ve Arm derleyicileri
       ikiye tümleyen davranışı garanti eder. */
    return (int32_t)((value ^ sign) - sign);
}

int16_t combine_le16(uint8_t lo, uint8_t hi)
{
    return (int16_t)(((uint16_t)hi << 8) | lo);
}

int main(void)
{
    assert(sign_extend(0x7FF, 12) == 2047);
    assert(sign_extend(0x800, 12) == -2048);
    assert(sign_extend(0xFFF, 12) == -1);
    assert(sign_extend(0x1FF, 10) == 511);
    assert(sign_extend(0x200, 10) == -512);
    assert(sign_extend(0xFFFF8000u, 16) == -32768);    /* üst bitler yok sayılır */
    assert(sign_extend(0x80000000u, 32) == INT32_MIN);
    assert(sign_extend(1, 1) == -1);                   /* 1 bitlik alan: 0 veya -1 */

    assert(combine_le16(0x30, 0xFF) == -208);
    assert(combine_le16(0xFF, 0x7F) == 32767);
    assert(combine_le16(0x00, 0x80) == -32768);

    printf("OK\n");
    return 0;
}
