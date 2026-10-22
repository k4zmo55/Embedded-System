/*
 * mask_bugs.c — Lab 4.2: Aşağıdaki beş yardımcı fonksiyonun her birinde bir bit
 * işlemi hatası var. Testleri çalıştır, FAIL veren fonksiyonları düzelt.
 * Çözüm: mask_fixed.c
 *
 * Derleme: make mask_bugs   (derleyici uyarılarını da oku!)
 */
#include <stdio.h>
#include <stdint.h>

/* (A) n. biti temizle */
uint32_t clear_bit(uint32_t reg, unsigned n)
{
    return reg | ~(1u << n);
}

/* (B) bit 11:8 alanına v yaz (diğer bitlere dokunma) */
uint32_t write_field(uint32_t reg, uint32_t v)
{
    return reg | (v << 8);
}

/* (C) bit 4 kurulu mu? */
int bit4_is_set(uint32_t reg)
{
    return (reg & 1u << 4 == 1u << 4);
}

/* (D) n. bit kurulu mu? (0 veya 1 döndürmeli) */
int bit_is_set(uint32_t reg, unsigned n)
{
    return (reg & (1u << n)) == 1u;
}

/* (E) n. biti tersle */
uint32_t toggle_bit(uint32_t reg, unsigned n)
{
    return reg & ~(1u << n);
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
