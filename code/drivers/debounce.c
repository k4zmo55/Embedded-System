/*
 * debounce.c — Buton sıçramasını süzen sayaç (Bölüm 15).
 *
 * Kararlı durumdan farklı her okuma sayacı artırır, aynı okuma sıfırlar. Sayaç eşiğe
 * ulaşınca yeni durum kabul edilir. Sıçrama sırasında okumalar 0-1 arasında gidip
 * geldiği için sayaç eşiğe ulaşamaz.
 */
#include "debounce.h"

void debounce_init(debounce_t *d, uint8_t threshold, uint8_t initial)
{
    d->state = initial ? 1u : 0u;
    d->count = 0u;
    d->threshold = threshold ? threshold : 1u;
}

debounce_event_t debounce_update(debounce_t *d, int raw)
{
    uint8_t in = raw ? 1u : 0u;

    if (in == d->state) {
        d->count = 0u;                  /* kararlı durumla aynı: saymaya baştan başla */
        return DEBOUNCE_NONE;
    }
    if (++d->count < d->threshold) {
        return DEBOUNCE_NONE;           /* henüz yeterince uzun değil */
    }
    d->state = in;                      /* yeni kararlı durum */
    d->count = 0u;
    return in ? DEBOUNCE_PRESSED : DEBOUNCE_RELEASED;
}
