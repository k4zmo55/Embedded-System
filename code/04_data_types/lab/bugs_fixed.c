/*
 * bugs_fixed.c — Lab 3.4 çözümü.
 *
 * (A) 1000 * 60 * 60 * 24 * 30 sağ taraf int aritmetiğiyle hesaplanır ve INT_MAX'ı
 *     aşar (işaretli taşma: tanımsız davranış). Sonucun uint64_t'ye atanması
 *     çarpmanın tipini değiştirmez. İlk sabiti 64 bit yapmak (UINT64_C(1000))
 *     bütün çarpımı 64 bit işaretsiz yapar.
 * (B) uint8_t i en fazla 255 olur; i < 300 her zaman doğrudur. Sayaç tipi,
 *     sınırı tutabilecek kadar geniş olmalı.
 * (C) sum işaretsiz: -10 eklemek büyük bir pozitif sayı ekler ve bölme de
 *     işaretsiz yapılır. Toplam işaretli olmalı.
 *
 * Derleme: make bugs_fixed
 */
#include <stdio.h>
#include <stdint.h>

uint64_t month_in_ms(void)
{
    uint64_t ms = UINT64_C(1000) * 60u * 60u * 24u * 30u;
    return ms;
}

unsigned clear_buffer(uint8_t *buf)
{
    unsigned count = 0;
    for (uint16_t i = 0; i < 300u; i++) {
        buf[i] = 0;
        count++;
    }
    return count;
}

int16_t average(const int16_t *t, uint16_t n)
{
    int32_t sum = 0;
    for (uint16_t i = 0; i < n; i++) {
        sum += t[i];
    }
    return (int16_t)(sum / n);
}

int main(void)
{
    static uint8_t buf[300];
    const int16_t temps[3] = { -10, -5, 3 };

    printf("(A) month_in_ms()  = %llu\n", (unsigned long long)month_in_ms());
    printf("(B) clear_buffer() = %u\n", clear_buffer(buf));
    printf("(C) average()      = %d\n", average(temps, 3));
    return 0;
}
