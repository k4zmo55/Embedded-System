/*
 * promotions.c — Tamsayı terfisi (integer promotion), olağan aritmetik dönüşümler
 * ve işaretli/işaretsiz karşılaştırma tuzakları (Bölüm 3.6).
 *
 * Her satır önce ifadeyi, sonra sonucunu yazar. Çıktıyı tahmin etmeye çalış,
 * sonra çalıştırıp karşılaştır.
 *
 * Derleme: make promotions        (uyarıları görmek için: make warnings)
 */
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    /* 1) uint8_t toplamı int'e terfi eder: taşma ancak geri atarken olur */
    uint8_t a = 200, b = 100;
    uint8_t sum8 = a + b;
    printf("1) a + b = %d, sum8 = %u, (a + b > 255) = %d\n", a + b, sum8, a + b > 255);

    /* 2) ~ işleci de int'e terfi ettirir: 0xF0'ın tersi 0x0F değil */
    uint8_t x = 0xF0;
    printf("2) ~x = 0x%X, (~x == 0x0F) = %d, ((uint8_t)~x == 0x0F) = %d\n",
           (unsigned)~x, ~x == 0x0F, (uint8_t)~x == 0x0F);

    /* 3) işaretli ile işaretsiz karşılaştırma: -1, işaretsize çevrilince dev bir sayı */
    int i = -1;
    unsigned int u = 1;
    printf("3) (i < u) = %d, (unsigned)i = %u\n", i < u, (unsigned)i);

    /* 4) sizeof işaretsizdir (size_t) */
    printf("4) (-1 < sizeof(int)) = %d\n", -1 < sizeof(int));

    /* 5) işaretsiz çıkarma asla negatif olmaz */
    unsigned int now = 5, start = 10;
    printf("5) now - start = %u, (now - start < 0) = %d\n", now - start, now - start < 0);

    /* 6) klasik mülakat sorusu */
    unsigned int six = 6;
    int minus20 = -20;
    printf("6) (six + minus20 > 6) ? %s\n", (six + minus20 > 6) ? "\"> 6\"" : "\"<= 6\"");

    /* 7) uint16_t çarpımı int'te yapılır; 65535 * 65535 int'e sığmaz */
    uint16_t m = 0xFFFF;
    uint32_t prod_bad = m * m;                 /* int * int: işaretli taşma, tanımsız */
    uint32_t prod_ok = (uint32_t)m * m;        /* uint32_t * uint32_t: tanımlı */
    printf("7) prod_bad = %lu, prod_ok = %lu\n", (unsigned long)prod_bad,
           (unsigned long)prod_ok);
    return 0;
}
