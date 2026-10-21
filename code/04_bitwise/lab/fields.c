/*
 * fields.c — Lab 4.4 çözümü: herhangi bir [hi:lo] alanı için genel maske, okuma ve
 * yazma fonksiyonları. Kenar durumları: tek bitlik alan, 32 bitlik alan, alana
 * sığmayan değer.
 *
 * Derleme: make fields   Çalıştırma: ./fields  (bütün testler geçerse "OK")
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

/* hi >= lo, ikisi de 0..31. (1u << 32) tanımsız olduğu için 32 bit genişlik ayrı. */
uint32_t bits_mask(unsigned hi, unsigned lo)
{
    unsigned width = hi - lo + 1u;
    uint32_t ones = (width >= 32u) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return ones << lo;
}

uint32_t field_extract(uint32_t reg, unsigned hi, unsigned lo)
{
    return (reg & bits_mask(hi, lo)) >> lo;
}

/* Değer alana sığmıyorsa fazla bitler atılır (komşu alanlar bozulmaz). */
uint32_t field_insert(uint32_t reg, unsigned hi, unsigned lo, uint32_t value)
{
    uint32_t mask = bits_mask(hi, lo);
    return (reg & ~mask) | ((value << lo) & mask);
}

int main(void)
{
    assert(bits_mask(7, 4) == 0x000000F0u);
    assert(bits_mask(0, 0) == 0x00000001u);
    assert(bits_mask(31, 31) == 0x80000000u);
    assert(bits_mask(31, 0) == 0xFFFFFFFFu);
    assert(bits_mask(14, 6) == 0x00007FC0u);          /* RCC_PLLCFGR_PLLN */

    assert(field_extract(0x24003010u, 14, 6) == 192u);  /* PLLN */
    assert(field_extract(0xA8000000u, 31, 30) == 2u);   /* MODER15 */
    assert(field_extract(0xDEADBEEFu, 31, 0) == 0xDEADBEEFu);

    assert(field_insert(0xFFFFFFFFu, 11, 8, 0x0u) == 0xFFFFF0FFu);
    assert(field_insert(0x00000000u, 11, 8, 0x1Fu) == 0x00000F00u);  /* fazlası atıldı */
    assert(field_insert(0x12345678u, 31, 0, 0xCAFEu) == 0x0000CAFEu);
    assert(field_insert(0x24003010u, 14, 6, 168u) == 0x24002A10u);

    printf("bits_mask(14, 6)            = 0x%08lX\n", (unsigned long)bits_mask(14, 6));
    printf("field_insert(.., 14, 6, 168) = 0x%08lX\n",
           (unsigned long)field_insert(0x24003010u, 14, 6, 168u));
    printf("OK\n");
    return 0;
}
