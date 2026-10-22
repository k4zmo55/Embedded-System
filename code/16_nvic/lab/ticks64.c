/*
 * ticks64.c — Lab 16.2 çözümü: kesmenin de kullandığı 64 bitlik sayaca ana koddan erişmek.
 *
 * 64 bitlik bir değişken 32 bitlik bir işlemcide tek bir bölünmez erişimle okunup yazılmaz:
 *   - Cortex-M4'te GCC okuma için tek LDRD üretir, ama ne C ne mimari bunun bölünmezliğini
 *     garanti eder; Cortex-M0'da (LDRD yok) iki ayrı LDR olur.
 *   - Ana koddaki "g_ticks += d" oku-değiştir-yaz'dır: okuma ile yazma arasına giren
 *     kesmenin artırması kaybolur. Bu her çekirdekte böyledir.
 *
 *   ticks_get_unsafe, ticks_add_unsafe   korumasız
 *   ticks_get, ticks_add                 kritik bölgeyle: her zaman doğru
 *
 *   make ticks64.lst        Cortex-M4
 *   make ticks64_m0.lst     aynı dosya Cortex-M0 için
 */
#include <stdint.h>
#include "cm4.h"

volatile uint64_t g_ticks;

void TIM2_IRQHandler(void)              /* periyodik bir kesme (Bölüm 19) */
{
    g_ticks++;
}

uint64_t ticks_get_unsafe(void)
{
    return g_ticks;
}

void ticks_add_unsafe(uint32_t d)       /* ör. uykudan sonra geçen süreyi eklemek */
{
    g_ticks += d;                       /* oku ... topla ... yaz: arada kesme gelebilir */
}

uint64_t ticks_get(void)
{
    uint32_t key = crit_enter();        /* PRIMASK = 1 */
    uint64_t t = g_ticks;
    crit_exit(key);                     /* eski PRIMASK */
    return t;
}

void ticks_add(uint32_t d)
{
    uint32_t key = crit_enter();
    g_ticks += d;
    crit_exit(key);
}
