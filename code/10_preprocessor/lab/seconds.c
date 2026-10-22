/*
 * seconds.c — Lab 9.2: "Bir yıldaki saniye sayısını makroyla yaz" ve taşma tuzağı.
 *
 * Derleme: make seconds   (GCC'nin uyarısına bak)    Çalıştırma: ./seconds
 */
#include <stdio.h>
#include <stdint.h>

/* Doğru: işaretsiz long ile hesaplanır; 31 536 000 32 bitlik int'e de sığar */
#define SECONDS_PER_YEAR      (60UL * 60UL * 24UL * 365UL)

/* HATALI: bütün sabitler int; çarpım int'te taşar */
#define MS_PER_YEAR_BAD       (1000 * 60 * 60 * 24 * 365)

/* Doğru: ilk sabit 64 bit, çarpım 64 bitte yapılır */
#define MS_PER_YEAR           (1000ULL * 60 * 60 * 24 * 365)

int main(void)
{
    printf("SECONDS_PER_YEAR = %lu\n", SECONDS_PER_YEAR);
    printf("MS_PER_YEAR_BAD  = %d\n", MS_PER_YEAR_BAD);
    printf("MS_PER_YEAR      = %llu\n", MS_PER_YEAR);
    return 0;
}
