/*
 * mask_fixed.c — Lab 4.2 çözümü.
 *
 * (A) Temizlemek için AND gerekir: reg & ~mask. OR ile ~mask bütün diğer bitleri 1 yapar.
 * (B) Alanı yazmadan önce temizlemek gerekir; v de alan genişliğine maskelenmeli.
 * (C) == işlecinin önceliği &'den yüksektir: reg & (1u<<4 == 1u<<4) = reg & 1.
 *     Bit işlemlerinde her zaman parantez kullan.
 * (D) reg & (1u << n) sonucu 0 veya (1u << n)'dir, 1 değil (n > 0 iken). Ya != 0
 *     ile karşılaştır ya da önce sağa kaydır.
 * (E) Terslemek XOR'dur.
 *
 * Derleme: make mask_fixed
 */
#include <stdio.h>
#include <stdint.h>

uint32_t clear_bit(uint32_t reg, unsigned n)
{
    return reg & ~(1u << n);
}

uint32_t write_field(uint32_t reg, uint32_t v)
{
    return (reg & ~(0xFu << 8)) | ((v & 0xFu) << 8);
}

int bit4_is_set(uint32_t reg)
{
    return (reg & (1u << 4)) != 0u;
}

int bit_is_set(uint32_t reg, unsigned n)
{
    return (int)((reg >> n) & 1u);
}

uint32_t toggle_bit(uint32_t reg, unsigned n)
{
    return reg ^ (1u << n);
}

static int failures;

static void check(const char *name, int ok)
{
    printf("  %-17s %s\n", name, ok ? "PASS" : "FAIL");
    failures += !ok;
}

int main(void)
{
    check("(A) clear_bit", clear_bit(0xFFu, 3) == 0xF7u && clear_bit(0x08u, 3) == 0u);
    check("(B) write_field", write_field(0xFFFFu, 0x5u) == 0xF5FFu);
    check("(C) bit4_is_set", bit4_is_set(0x10u) && !bit4_is_set(0x0Fu));
    check("(D) bit_is_set", bit_is_set(0x10u, 4) == 1 && bit_is_set(0x01u, 0) == 1);
    check("(E) toggle_bit", toggle_bit(0x00u, 2) == 0x04u && toggle_bit(0x04u, 2) == 0u);
    printf("%d hata\n", failures);
    return failures != 0;
}
