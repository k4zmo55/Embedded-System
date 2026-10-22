/*
 * big_array.c — Lab 2.4: RAM'in neredeyse tamamını kaplayan bir tampon.
 * 125 KB'lık .bss değişkeni; 128 KB'lık RAM'de stack'e 3 KB'tan az yer kalır.
 */
#include <stdint.h>

uint8_t big_buffer[125 * 1024];        /* .bss */
