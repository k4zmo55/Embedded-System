/*
 * special_regs.c — Özel register'lara MRS/MSR ile erişimin ürettiği kod (Bölüm 10.3).
 *
 * Sadece ARM için derlenir:  make special_regs.lst
 */
#include <stdint.h>
#include "core_regs.h"

uint32_t read_control(void)  { return __get_CONTROL(); }
uint32_t read_xpsr(void)     { return __get_xPSR(); }
uint32_t read_ipsr(void)     { return __get_IPSR(); }
uint32_t read_msp(void)      { return __get_MSP(); }
void     write_psp(uint32_t v) { __set_PSP(v); }

/* Thread modunda PSP'ye geç (yetkili kalır) */
void use_psp(void)
{
    __set_CONTROL(__get_CONTROL() | CONTROL_SPSEL);
}

/* Kesmeleri kısa süre kapatan kritik bölge: PRIMASK'ı sakla, kapat, geri yükle */
void counter_add_atomic(volatile uint32_t *counter, uint32_t n)
{
    uint32_t primask = __get_PRIMASK();
    __asm__ volatile("cpsid i" ::: "memory");
    *counter += n;
    __set_PRIMASK(primask);
}

/* BASEPRI: önceliği 0x50 ve daha düşük (sayı olarak >= 0x50) kesmeleri maskele */
void mask_low_priority(void)
{
    __set_BASEPRI(0x50u);
}
