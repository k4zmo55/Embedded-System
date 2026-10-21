/*
 * core_regs.h — Cortex-M4 özel register'larına erişim (Bölüm 10).
 *
 * Özel register'lar (xPSR, CONTROL, MSP, PSP, PRIMASK, BASEPRI, FAULTMASK) bellek
 * adresinde değildir; sadece MRS (oku) ve MSR (yaz) komutlarıyla erişilir. C'de bunun
 * için inline assembly gerekir. CMSIS'te aynı işi __get_CONTROL(), __set_PSP() ...
 * fonksiyonları yapar (cmsis_gcc.h); adlar bilerek aynı seçildi.
 */
#ifndef CORE_REGS_H
#define CORE_REGS_H

#include <stdint.h>

#define CONTROL_nPRIV   (1u << 0)     /* 1: Thread modu yetkisiz (unprivileged) */
#define CONTROL_SPSEL   (1u << 1)     /* 1: Thread modunda PSP kullanılır */
#define CONTROL_FPCA    (1u << 2)     /* 1: FPU bağlamı aktif */

static inline __attribute__((always_inline)) uint32_t __get_CONTROL(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, control" : "=r"(v));
    return v;
}

/* CONTROL değiştikten sonra ISB: sonraki komutlar yeni ayarla çalışsın (PM0214 4.x) */
static inline __attribute__((always_inline)) void __set_CONTROL(uint32_t v)
{
    __asm__ volatile("msr control, %0\n\tisb" : : "r"(v) : "memory");
}

static inline __attribute__((always_inline)) uint32_t __get_xPSR(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, xpsr" : "=r"(v));
    return v;
}

static inline __attribute__((always_inline)) uint32_t __get_IPSR(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, ipsr" : "=r"(v));
    return v;
}

static inline __attribute__((always_inline)) uint32_t __get_MSP(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, msp" : "=r"(v));
    return v;
}

static inline __attribute__((always_inline)) uint32_t __get_PSP(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, psp" : "=r"(v));
    return v;
}

static inline __attribute__((always_inline)) void __set_PSP(uint32_t v)
{
    __asm__ volatile("msr psp, %0" : : "r"(v));
}

static inline __attribute__((always_inline)) uint32_t __get_PRIMASK(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, primask" : "=r"(v));
    return v;
}

static inline __attribute__((always_inline)) void __set_PRIMASK(uint32_t v)
{
    __asm__ volatile("msr primask, %0" : : "r"(v) : "memory");
}

static inline __attribute__((always_inline)) void __set_BASEPRI(uint32_t v)
{
    __asm__ volatile("msr basepri, %0" : : "r"(v) : "memory");
}

static inline __attribute__((always_inline)) uint32_t __get_SP(void)
{
    uint32_t v;
    __asm__ volatile("mov %0, sp" : "=r"(v));
    return v;
}

#endif
