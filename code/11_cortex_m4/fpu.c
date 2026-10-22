/*
 * fpu.c — FPU'yu açmak ve kayan nokta kodunun FPU ile/FPU'suz hali (Bölüm 10.9).
 *
 *   make fpu_hard.lst    -mfloat-abi=hard -mfpu=fpv4-sp-d16: FPU komutları (vmul.f32 ...)
 *   make fpu_soft.lst    -mfloat-abi=soft: kütüphane çağrıları (__aeabi_fmul ...)
 */
#include <stdint.h>

#define SCB_CPACR   (*(volatile uint32_t *)0xE000ED88u)    /* PM0214 4.6.1 */
#define FPU_FPCCR   (*(volatile uint32_t *)0xE000EF34u)    /* PM0214 4.6.2 */

/* CP10 ve CP11'e tam erişim ver: bit 23:20 = 0b1111. Sonra DSB + ISB. */
void fpu_enable(void)
{
    SCB_CPACR |= (0xFu << 20);
    __asm__ volatile("dsb\n\tisb" ::: "memory");
}

/* Varsayılan: ASPEN = 1, LSPEN = 1 (tembel stacking açık) */
uint32_t fpu_lazy_enabled(void)
{
    return (FPU_FPCCR >> 30) & 3u;
}

/* Basit bir filtre: y = y + k * (x - y) */
float lowpass(float y, float x, float k)
{
    return y + k * (x - y);
}
