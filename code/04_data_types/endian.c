/*
 * endian.c — Bir 32 bitlik değerin bellekte byte byte nasıl durduğunu gösterir,
 * sistemin endianness'ını bulur ve byte sırasını çevirir (Bölüm 3.7).
 *
 * swap32() Cortex-M4'te -O2 ile tek bir REV komutuna derlenir:
 *   make endian_arm.s ve endian_arm.s içinde swap32'ye bak.
 *
 * Derleme: make endian
 */
#include <stdio.h>
#include <stdint.h>

uint32_t swap32(uint32_t v)
{
    return ((v & 0x000000FFu) << 24) |
           ((v & 0x0000FF00u) << 8)  |
           ((v & 0x00FF0000u) >> 8)  |
           ((v & 0xFF000000u) >> 24);
}

uint16_t swap16(uint16_t v)
{
    return (uint16_t)((v << 8) | (v >> 8));
}

/* Ağdan veya bir sensörden gelen big-endian 4 byte'ı, işlemcinin endianness'ından
   bağımsız olarak sayıya çevirir. */
uint32_t load_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  |  (uint32_t)p[3];
}

int is_little_endian(void)
{
    uint32_t one = 1;
    return *(const uint8_t *)&one == 1;    /* en düşük adresteki byte 1 mi? */
}

int main(void)
{
    uint32_t value = 0x12345678u;
    const uint8_t *bytes = (const uint8_t *)&value;

    printf("value = 0x%08lX\n", (unsigned long)value);
    for (int i = 0; i < 4; i++) {
        printf("  adres+%d: 0x%02X\n", i, bytes[i]);
    }
    printf("little-endian mi? %s\n", is_little_endian() ? "evet" : "hayir");
    printf("swap32(0x12345678) = 0x%08lX\n", (unsigned long)swap32(value));
    printf("swap16(0xABCD)     = 0x%04X\n", swap16(0xABCDu));

    const uint8_t packet[4] = { 0x00, 0x01, 0xE2, 0x40 };   /* 123456, big-endian */
    printf("load_be32(00 01 E2 40) = %lu\n", (unsigned long)load_be32(packet));
    return 0;
}
