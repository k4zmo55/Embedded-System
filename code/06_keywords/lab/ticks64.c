/*
 * ticks64.c — Lab 5.4: volatile atomikliği garanti etmez.
 *
 * SysTick ISR'ı 64 bitlik bir sayacı artırıyor. 32 bitlik Cortex-M4 bunu iki ayrı
 * 32 bitlik bellek erişimiyle okur/yazar. Ana kod alt yarıyı okuduktan sonra
 * kesme gelir ve sayaç 0x0000_0000_FFFF_FFFF -> 0x0000_0001_0000_0000 olursa,
 * ana kod 0x0000_0001_FFFF_FFFF gibi hiç var olmamış bir değer görür.
 *
 *   ticks_read_bad()   : volatile ama atomik değil
 *   ticks_read_retry() : üst yarı değişmeyene kadar tekrar oku (kesmeleri kapatmadan)
 *   ticks_read_irqoff(): kısa bir kritik bölge (PRIMASK)
 *
 * Derleme ve karşılaştırma: make ticks64.lst
 */
#include <stdint.h>

static volatile uint64_t g_ticks64;

void SysTick_Handler(void)
{
    g_ticks64++;
}

uint64_t ticks_read_bad(void)
{
    return g_ticks64;
}

uint64_t ticks_read_retry(void)
{
    volatile uint32_t *const half = (volatile uint32_t *)&g_ticks64;   /* [0] alt, [1] üst */
    uint32_t hi, lo;

    do {
        hi = half[1];
        lo = half[0];
    } while (hi != half[1]);        /* arada taşma olduysa tekrar */
    return ((uint64_t)hi << 32) | lo;
}

uint64_t ticks_read_irqoff(void)
{
    uint32_t primask;
    uint64_t value;

    __asm__ volatile("mrs %0, primask" : "=r"(primask));   /* eski durumu sakla  */
    __asm__ volatile("cpsid i" ::: "memory");              /* kesmeleri kapat    */
    value = g_ticks64;
    __asm__ volatile("msr primask, %0" :: "r"(primask) : "memory");   /* geri yükle */
    return value;
}
