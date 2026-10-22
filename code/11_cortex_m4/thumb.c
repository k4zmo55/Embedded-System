/*
 * thumb.c — Thumb-2: 16 ve 32 bitlik komutlar (Bölüm 10.7).
 *
 *   make thumb.lst    komutların makine kodu (byte'larıyla) ve uzunlukları
 */
#include <stdint.h>

/* Bir dizinin toplamı: yükleme, toplama, karşılaştırma, dallanma */
int32_t sum(const int32_t *a, uint32_t n)
{
    int32_t s = 0;
    for (uint32_t i = 0; i < n; i++) {
        s += a[i];
    }
    return s;
}

/* Büyük sabit ve bit alanı: 32 bitlik komutlar gerekir */
uint32_t pack(uint32_t reg, uint32_t field)
{
    reg &= ~(0xFu << 20);           /* bit 23:20 temizle */
    reg |= (field & 0xFu) << 20;    /* BFI */
    return reg + 0x12345u;          /* 16 bitlik komuta sığmayan sabit */
}
