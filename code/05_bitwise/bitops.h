/*
 * bitops.h — Bit ve register alanı işlemleri için makrolar ve inline fonksiyonlar
 * (Bölüm 5). Kitabın sürücü kütüphanesi (code/drivers/) bu başlığı kullanır.
 *
 * Adlandırma CMSIS ile aynı: bir alan için
 *   XXX_Pos  : alanın en düşük bitinin numarası
 *   XXX_Msk  : alanın bitlerinin 1 olduğu maske (zaten yerine kaydırılmış)
 * Örnek: GPIO_MODER12_Pos = 24, GPIO_MODER12_Msk = 0x3u << 24
 */
#ifndef BITOPS_H
#define BITOPS_H

#include <stdint.h>

/* Tek bit: BIT(3) = 0x00000008. 1u: işaretsiz, BIT(31) tanımlı. */
#define BIT(n)                  (1u << (n))

/* hi..lo aralığındaki bitlerin maskesi: BITS_MASK(7, 4) = 0x000000F0.
   Genişlik 32 olduğunda 1u << 32 tanımsız olacağı için ~0u'dan kaydırılır. */
#define BITS_MASK(hi, lo)       ((~0u >> (31u - (hi))) & (~0u << (lo)))

/* Dört temel işlem (reg bir değişken veya register olabilir) */
#define SET_BITS(reg, mask)     ((reg) |= (mask))
#define CLEAR_BITS(reg, mask)   ((reg) &= ~(mask))
#define TOGGLE_BITS(reg, mask)  ((reg) ^= (mask))
#define READ_BITS(reg, mask)    ((reg) & (mask))

/* Alanı oku / alana yaz. value, alanın genişliğini aşarsa fazlası atılır. */
#define FIELD_GET(reg, msk, pos)        (((reg) & (msk)) >> (pos))
#define FIELD_PREP(value, msk, pos)     (((uint32_t)(value) << (pos)) & (msk))
#define FIELD_SET(reg, msk, pos, value) \
    ((reg) = ((reg) & ~(msk)) | FIELD_PREP((value), (msk), (pos)))

/* Aynı işlemlerin tip denetimli inline fonksiyon karşılıkları. Makrodan farkı:
   argümanlar bir kez değerlendirilir ve tipleri uint32_t'ye çevrilir (Bölüm 10). */
static inline uint32_t bit_is_set(uint32_t value, unsigned n)
{
    return (value >> n) & 1u;
}

static inline uint32_t field_get(uint32_t value, uint32_t msk, unsigned pos)
{
    return (value & msk) >> pos;
}

static inline uint32_t field_set(uint32_t value, uint32_t msk, unsigned pos, uint32_t field)
{
    return (value & ~msk) | ((field << pos) & msk);
}

#endif /* BITOPS_H */
