/*
 * predict.c — Lab 6.1: Her printf'in çıktısını ÖNCE tahmin et, sonra çalıştır.
 *
 * Derleme: make predict    Çalıştırma: ./predict
 */
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint32_t w[4] = { 0x11223344u, 0x55667788u, 0x99AABBCCu, 0xDDEEFF00u };
    uint32_t *pw = w;
    uint8_t  *pb = (uint8_t *)w;                  /* aynı belleğe byte byte bakış */
    uint16_t *ph = (uint16_t *)&w[1];

    printf("(a) *(pw + 2)        = 0x%08X\n", (unsigned)*(pw + 2));
    printf("(b) *(pb + 2)        = 0x%02X\n", (unsigned)*(pb + 2));      /* little-endian! */
    printf("(c) pb[4]            = 0x%02X\n", (unsigned)pb[4]);
    printf("(d) *ph              = 0x%04X\n", (unsigned)*ph);
    printf("(e) ph[1]            = 0x%04X\n", (unsigned)ph[1]);
    printf("(f) &w[3] - pw       = %d\n", (int)(&w[3] - pw));
    printf("(g) (uint8_t *)&w[3] - pb = %d\n", (int)((uint8_t *)&w[3] - pb));

    char s[] = "GPIO";
    char *p = s;
    printf("(h) *p++             = %c\n", *p++);
    printf("(i) *++p             = %c\n", *++p);
    printf("(j) ++*p             = %c\n", ++*p);              /* gösterilen karakter artar */
    printf("(k) s                = %s\n", s);
    printf("(l) sizeof(s)          = %d\n", (int)sizeof(s));
    return 0;
}
