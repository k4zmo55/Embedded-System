/*
 * pre_demo.c — Önişlemcinin çıktısını görmek (Bölüm 9.1).
 *
 *   make pre_demo.i      önişlemci çıktısı (gcc -E -P): derleyicinin gerçekte gördüğü metin
 */
#include "board.h"

#define LED_PIN        12u
#define LED_MASK       (1u << LED_PIN)
#define DELAY_LOOPS    (CPU_HZ / 1000u)          /* board.h'den gelen CPU_HZ */

/* Bu bir yorum: önişlemci yorumları siler */
unsigned led_mask(void)
{
    return LED_MASK;
}

unsigned delay_loops(void)
{
#if DEBUG_BUILD
    return DELAY_LOOPS * 10u;                    /* debug: daha yavaş yanıp sönsün */
#else
    return DELAY_LOOPS;
#endif
}
