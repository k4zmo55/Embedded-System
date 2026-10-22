/*
 * warn.c — Bölüm 12: -Wall -Wextra'nın yakalamadığı üç hata.
 *
 *   make warn     -Wshadow -Wconversion -Wdouble-promotion ile derler
 */
#include <stdint.h>

static uint32_t count;

uint8_t to_percent(uint32_t raw)
{
    return raw * 100u / 4095u;          /* -Wconversion: 32 bit -> 8 bit sessiz kırpma */
}

uint32_t add_count(uint32_t n)
{
    uint32_t count = n + 1u;            /* -Wshadow: dışarıdaki count'u gölgeliyor */
    return count;
}

float scale(float x)
{
    return x * 0.5;                     /* -Wdouble-promotion: hesap double'da yapılıyor */
}

uint32_t get_count(void)
{
    return count;
}
