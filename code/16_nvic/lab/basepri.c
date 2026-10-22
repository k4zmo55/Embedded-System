/*
 * basepri.c — Lab 16.3 çözümü: BASEPRI ile seçici, iç içe çağrılabilen kritik bölge.
 *
 * PRIMASK bütün kesmeleri kapatır. BASEPRI sadece önceliği belli bir değer ve daha düşük
 * olanları (sayı olarak büyük veya eşit) maskeler; acil kesmeler (ör. motor koruması,
 * öncelik 0..4) çalışmaya devam eder.
 *
 * crit_enter_prio BASEPRI_MAX kullanır: içteki çağrı maskeyi gevşetemez, sadece sıkılaştırır.
 *
 *   make basepri.lst
 */
#include <stdint.h>
#include "cm4.h"

#define PRIO_SHARED   5u                /* paylaşılan veriye dokunan en yüksek öncelikli kesme */

volatile uint32_t g_shared;

void update_shared(uint32_t v)
{
    uint32_t key = crit_enter_prio(PRIO_SHARED);    /* öncelik 5..15 maskelendi */
    g_shared += v;                                  /* öncelik 0..4 hâlâ gelebilir */
    crit_exit_prio(key);
}

void update_twice(uint32_t v)
{
    uint32_t key = crit_enter_prio(PRIO_SHARED);
    update_shared(v);                   /* iç içe: içteki çıkış dıştakinin maskesini bozmaz */
    update_shared(v);
    crit_exit_prio(key);
}
