/*
 * lookup.c — Lab 4.5 çözümü: tablo (lookup table) ile bit sayma ve bit ters çevirme.
 *
 * 16 elemanlı (nibble) tablolar 16 byte yer kaplar ve her byte'ı iki tablo
 * erişimiyle işler: hız ile bellek arasındaki klasik ödünleşim. 256 elemanlı
 * bir tablo daha hızlıdır ama 256 byte Flash harcar.
 *
 * Derleme: make lookup   Çalıştırma: ./lookup
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

static const uint8_t nibble_bits[16] = {
    0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4
};

static const uint8_t nibble_reverse[16] = {
    0x0, 0x8, 0x4, 0xC, 0x2, 0xA, 0x6, 0xE,
    0x1, 0x9, 0x5, 0xD, 0x3, 0xB, 0x7, 0xF
};

unsigned popcount_table(uint32_t x)
{
    unsigned count = 0;
    while (x) {
        count += nibble_bits[x & 0xFu];
        x >>= 4;
    }
    return count;
}

uint8_t reverse_byte(uint8_t b)
{
    return (uint8_t)((nibble_reverse[b & 0xFu] << 4) | nibble_reverse[b >> 4]);
}

uint32_t reverse32_table(uint32_t x)
{
    return ((uint32_t)reverse_byte((uint8_t)x) << 24) |
           ((uint32_t)reverse_byte((uint8_t)(x >> 8)) << 16) |
           ((uint32_t)reverse_byte((uint8_t)(x >> 16)) << 8) |
            (uint32_t)reverse_byte((uint8_t)(x >> 24));
}

int main(void)
{
    assert(popcount_table(0) == 0 && popcount_table(0xFFFFFFFFu) == 32);
    assert(popcount_table(0xA5u) == 4);
    assert(reverse_byte(0x01) == 0x80 && reverse_byte(0xF0) == 0x0F && reverse_byte(0xA5) == 0xA5);
    assert(reverse32_table(0x12345678u) == 0x1E6A2C48u);

    printf("popcount_table(0xDEADBEEF) = %u\n", popcount_table(0xDEADBEEFu));
    printf("reverse_byte(0x13)         = 0x%02X\n", reverse_byte(0x13));
    printf("OK\n");
    return 0;
}
