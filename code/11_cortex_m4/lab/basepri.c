/*
 * basepri.c — Bölüm 16 (kritik bölge), eski Lab 10.4: BASEPRI ile seçici kritik bölge.
 *
 * PRIMASK bütün kesmeleri kapatır. BASEPRI ise sadece önceliği belli bir değerden
 * düşük (sayı olarak büyük veya eşit) olanları maskeler; acil kesmeler çalışmaya devam eder.
 * STM32F4'te öncelik alanı 4 bit (bit 7:4): 16 seviye, 0 en yüksek.
 *
 *   make basepri.lst
 */
#include <stdint.h>
#include "../core_regs.h"

static inline uint32_t basepri_get(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, basepri" : "=r"(v));
    return v;
}

/* Önceliği 5 ve daha düşük kesmeleri maskele; eski değeri döndür */
static inline uint32_t crit_enter(void)
{
    uint32_t old = basepri_get();
    __asm__ volatile("msr basepri_max, %0" : : "r"(5u << 4) : "memory");  /* sadece yükseltir */
    return old;
}

static inline void crit_exit(uint32_t old)
{
    __set_BASEPRI(old);
}

volatile uint32_t g_shared;

void update_shared(uint32_t v)
{
    uint32_t key = crit_enter();
    g_shared += v;                  /* öncelik 0..4 kesmeleri hâlâ gelebilir */
    crit_exit(key);
}
