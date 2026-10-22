/*
 * predict.c — Lab 3.2: Her printf satırının çıktısını ÖNCE kâğıda yaz, sonra
 * programı çalıştırıp karşılaştır. Cevaplar ve açıklamaları kitapta (3.15).
 *
 * Derleme: make predict
 */
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t  a = 0x80;
    int8_t   b = (int8_t)a;                     /* (1) */
    uint16_t c = 40000;
    int16_t  d = (int16_t)c;                    /* (2) */
    uint8_t  e = 10, f = 20;
    unsigned int g = 3;
    int h = -5;

    printf("(1) b = %d\n", b);
    printf("(2) d = %d\n", d);
    printf("(3) e - f = %d\n", e - f);          /* uint8_t - uint8_t */
    printf("(4) g + h > 0 ? %s\n", (g + h > 0) ? "evet" : "hayir");
    printf("(5) 7 / 2 = %d, -7 / 2 = %d, -7 %% 2 = %d\n", 7 / 2, -7 / 2, -7 % 2);
    printf("(6) 0x7F + 1 sonucu int8_t'ye: %d\n", (int8_t)(0x7F + 1));
    printf("(7) sizeof('A') = %zu\n", sizeof('A'));
    printf("(8) (uint8_t)300 = %u\n", (uint8_t)300);
    return 0;
}
