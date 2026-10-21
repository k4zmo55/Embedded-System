/*
 * macro_traps.c — Makro tuzakları: parantez, yan etki, çift değerlendirme (Bölüm 9.2).
 *
 * Derleme: make macro_traps   (GCC'nin uyarılarına bak)    Çalıştırma: ./macro_traps
 * Açılımı görmek için:          make macro_traps.i
 */
#include <stdio.h>

/* HATALI: parametreler ve gövde parantezsiz */
#define SQUARE_BAD(x)   x * x
#define DOUBLE_BAD(x)   x + x

/* DOĞRU: her parametre ve bütün gövde parantez içinde */
#define SQUARE(x)       ((x) * (x))
#define DOUBLE(x)       ((x) + (x))

/* Klasik MIN: parantezli ama argümanları İKİ KEZ değerlendirir */
#define MIN(a, b)       ((a) < (b) ? (a) : (b))

static int s_calls;

static int read_sensor(void)        /* her çağrıda farklı değer döndüren "sensör" */
{
    s_calls++;
    return 10 * s_calls;
}

int main(void)
{
    printf("== 1) parantez ==\n");
    printf("SQUARE_BAD(1 + 2) = %d   (beklenen 9)\n", SQUARE_BAD(1 + 2));
    printf("SQUARE(1 + 2)     = %d\n", SQUARE(1 + 2));
    printf("10 * DOUBLE_BAD(3) = %d  (beklenen 60)\n", 10 * DOUBLE_BAD(3));
    printf("10 * DOUBLE(3)     = %d\n", 10 * DOUBLE(3));

    printf("\n== 2) çift değerlendirme ==\n");
    s_calls = 0;
    int m = MIN(read_sensor(), 25);
    printf("MIN(read_sensor(), 25) = %d, read_sensor %d kez çağrıldı\n", m, s_calls);

    printf("\n== 3) yan etkili argüman ==\n");
    int i = 3;
    int sq = SQUARE(i++);             /* ((i++) * (i++)): tanımsız davranış */
    printf("SQUARE(i++) = %d, i = %d  (tanımsız davranış!)\n", sq, i);
    return 0;
}
