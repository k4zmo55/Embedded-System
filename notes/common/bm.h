/*
 * bm.h — Bare-metal yardımcıları (çalışma notları, her çevre birimi için ortak).
 *
 * Her çevre birimi sürücüsünde aynı beş iş tekrar eder:
 *   1. Bir bit/alan maskesi kurmak             BM_BIT, BM_MASK
 *   2. Bir alanı diğer bitlere dokunmadan yazmak  bm_field_write (read-modify-write)
 *   3. Bir alanı okumak                         bm_field_get
 *   4. Bir durum bitini süre sınırıyla beklemek   bm_wait, bm_wait_set, bm_wait_clear
 *   5. Parametre kontrolü                       BM_CHECK, bm_field_fits
 *
 * Fonksiyonlar register'ı `volatile uint32_t *` olarak alır. Kartta &RCC->CR
 * verilir; host'ta düz bir değişkenin adresi verilir. Böylece aynı kod
 * bilgisayarda test edilir (notes/01_rcc/code/test/).
 *
 * Sadece başlık dosyası; derlemek için -I<yol>/notes/common yeterli.
 */
#ifndef BM_H
#define BM_H

#include <stdbool.h>
#include <stdint.h>

/* ------------------------------------------------------------------ */
/* Maskeler                                                            */
/* ------------------------------------------------------------------ */
#define BM_BIT(n)            (1u << (n))
/* width bitlik alanın pos'tan başlayan maskesi: BM_MASK(2, 6) = 0xC0 */
#define BM_MASK(width, pos)  ((((width) >= 32u) ? 0xFFFFFFFFu : (BM_BIT(width) - 1u)) << (pos))

/* Ham adresle register (ilk deneylerde; sürücülerde struct kullan) */
#define BM_REG32(addr)       (*(volatile uint32_t *)(uintptr_t)(addr))

/* ------------------------------------------------------------------ */
/* Ortak dönüş kodu                                                    */
/* ------------------------------------------------------------------ */
typedef enum {
    BM_OK = 0,
    BM_ETIMEOUT,                    /* beklenen bit zamanında gelmedi */
    BM_EINVAL,                      /* parametre sınırların dışında */
    BM_EBUSY                        /* donanım şu an değiştirilemez */
} bm_status_t;

/* Koşul tutmazsa err ile çık. Sadece bm_status_t döndüren fonksiyonlarda. */
#define BM_CHECK(cond, err)  do { if (!(cond)) { return (err); } } while (0)

/* ------------------------------------------------------------------ */
/* Bit ve alan işlemleri                                               */
/* ------------------------------------------------------------------ */
static inline void bm_set(volatile uint32_t *reg, uint32_t mask)
{
    *reg |= mask;                                   /* maskedeki bitler 1 */
}

static inline void bm_clear(volatile uint32_t *reg, uint32_t mask)
{
    *reg &= ~mask;                                  /* maskedeki bitler 0 */
}

static inline bool bm_is_set(const volatile uint32_t *reg, uint32_t mask)
{
    return (*reg & mask) == mask;
}

/* Değer alana sığıyor mu? (mask >> pos) alanın en büyük değeridir. */
static inline bool bm_field_fits(uint32_t mask, uint32_t pos, uint32_t val)
{
    return val <= (mask >> pos);
}

static inline uint32_t bm_field_get(uint32_t regval, uint32_t mask, uint32_t pos)
{
    return (regval & mask) >> pos;
}

/*
 * Alanı temizle, yeni değeri yaz; diğer bitler korunur.
 * Tek okuma + tek yazma: `|=` ile değer yazmak eski 1'leri silemez.
 */
static inline void bm_field_write(volatile uint32_t *reg, uint32_t mask, uint32_t pos,
                                  uint32_t val)
{
    *reg = (*reg & ~mask) | ((val << pos) & mask);
}

/* ------------------------------------------------------------------ */
/* Bekleme                                                             */
/* ------------------------------------------------------------------ */
#ifndef BM_TIMEOUT_LOOPS
#define BM_TIMEOUT_LOOPS  100000u           /* HSI 16 MHz'de kabaca 30 ms */
#endif

/* (*reg & mask) == expect olana kadar en çok `loops` tur bekler. */
static inline bm_status_t bm_wait(const volatile uint32_t *reg, uint32_t mask,
                                  uint32_t expect, uint32_t loops)
{
    while (loops-- > 0u) {
        if ((*reg & mask) == expect) {
            return BM_OK;
        }
    }
    return BM_ETIMEOUT;
}

#define bm_wait_set(reg, mask, loops)    bm_wait((reg), (mask), (mask), (loops))
#define bm_wait_clear(reg, mask, loops)  bm_wait((reg), (mask), 0u, (loops))

/* ------------------------------------------------------------------ */
/* Bariyer                                                             */
/* ------------------------------------------------------------------ */
/* DSB: önceki yazmalar bitmeden sonraki komuta geçme (errata 2.2.13). */
#if defined(__arm__)
static inline void bm_dsb(void) { __asm__ volatile("dsb" ::: "memory"); }
#else
static inline void bm_dsb(void) { }         /* host testlerinde etkisiz */
#endif

/* ------------------------------------------------------------------ */
/* Kısa kritik bölge                                                   */
/* ------------------------------------------------------------------ */
/*
 * Kesmeleri kapat, eski PRIMASK'i döndür; bm_irq_restore ile geri yükle.
 * İç içe çağrılabilir: dıştaki bölge kesmeleri kapalı bulursa kapalı bırakır.
 *   uint32_t k = bm_irq_save();  ... ;  bm_irq_restore(k);
 */
#if defined(__arm__)
static inline uint32_t bm_irq_save(void)
{
    uint32_t primask;
    __asm__ volatile("mrs %0, primask\n\tcpsid i" : "=r"(primask) :: "memory");
    return primask;
}
static inline void bm_irq_restore(uint32_t primask)
{
    __asm__ volatile("msr primask, %0" :: "r"(primask) : "memory");
}
#else
static inline uint32_t bm_irq_save(void) { return 0u; }
static inline void bm_irq_restore(uint32_t primask) { (void)primask; }
#endif

#endif /* BM_H */
