/*
 * cm4.h — Cortex-M4 çekirdek yardımcıları ve kritik bölge (Bölüm 16).
 *
 * Özel register'lara (PRIMASK, BASEPRI) erişim ve bariyer komutları; adlar CMSIS ile aynı
 * (Bölüm 11'deki core_regs.h'nin sürücülerde kullanılan kısmı).
 *
 * Kritik bölge: araya kesme girmeden çalışması gereken kısa kod parçası.
 *
 *   uint32_t key = crit_enter();       // bütün kesmeleri kapat (PRIMASK), eski durumu sakla
 *   ...                                // paylaşılan veriye eriş
 *   crit_exit(key);                    // eski duruma dön (iç içe çağrılabilir)
 *
 *   uint32_t key = crit_enter_prio(5); // sadece önceliği 5..15 olanları kapat (BASEPRI)
 *   ...                                // öncelik 0..4 kesmeler çalışmaya devam eder
 *   crit_exit_prio(key);
 */
#ifndef CM4_H
#define CM4_H

#include <stdint.h>
#include "stm32f407xx.h"

#define CM4_INLINE  static inline __attribute__((always_inline))

CM4_INLINE void __enable_irq(void)  { __asm__ volatile("cpsie i" ::: "memory"); }
CM4_INLINE void __disable_irq(void) { __asm__ volatile("cpsid i" ::: "memory"); }
CM4_INLINE void __DSB(void)         { __asm__ volatile("dsb" ::: "memory"); }
CM4_INLINE void __ISB(void)         { __asm__ volatile("isb" ::: "memory"); }
CM4_INLINE void __WFI(void)         { __asm__ volatile("wfi"); }

CM4_INLINE uint32_t __get_PRIMASK(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, primask" : "=r"(v));
    return v;
}

CM4_INLINE void __set_PRIMASK(uint32_t v)
{
    __asm__ volatile("msr primask, %0" : : "r"(v) : "memory");
}

CM4_INLINE uint32_t __get_BASEPRI(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, basepri" : "=r"(v));
    return v;
}

CM4_INLINE void __set_BASEPRI(uint32_t v)
{
    __asm__ volatile("msr basepri, %0" : : "r"(v) : "memory");
}

/* Sadece maskeyi sıkılaştırır: yeni değer eskisinden daha yüksek öncelikliyse yazılır */
CM4_INLINE void __set_BASEPRI_MAX(uint32_t v)
{
    __asm__ volatile("msr basepri_max, %0" : : "r"(v) : "memory");
}

/* --- Kritik bölge: bütün kesmeler ------------------------------------ */
CM4_INLINE uint32_t crit_enter(void)
{
    uint32_t key = __get_PRIMASK();     /* kesmeler zaten kapalı mıydı? */
    __disable_irq();                    /* PRIMASK = 1 */
    return key;
}

CM4_INLINE void crit_exit(uint32_t key)
{
    __set_PRIMASK(key);                 /* eski durum: iç içe kullanımda dıştaki açar */
}

/* --- Seçici kritik bölge: önceliği prio ve daha düşük olanlar --------- */
CM4_INLINE uint32_t crit_enter_prio(uint32_t prio)
{
    uint32_t key = __get_BASEPRI();
    __set_BASEPRI_MAX(prio << (8u - NVIC_PRIO_BITS));   /* öncelik bit 7:4'te */
    return key;
}

CM4_INLINE void crit_exit_prio(uint32_t key)
{
    __set_BASEPRI(key);
}

#endif /* CM4_H */
