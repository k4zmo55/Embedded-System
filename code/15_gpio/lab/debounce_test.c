/*
 * debounce_test.c — Lab 15.2 çözümü: debounce modülünü host'ta test eder.
 *
 * Bir buton basışı ve bırakılışı, kenarlarında sıçrayan (0-1 gidip gelen) bir ham sinyal
 * olarak üretilir; her milisaniye debounce_update() çağrılır. Beklenen: tek PRESSED ve tek
 * RELEASED olayı. Aynı sinyal süzülmeden sayılsaydı kaç "basış" görülürdü, o da yazılır.
 *
 *   make debounce_test
 *   ./debounce_test
 */
#include <stdio.h>
#include "debounce.h"

/* 0-1 dizisi: her karakter 1 ms. Basışta 6 ms, bırakışta 5 ms sıçrama var. */
static const char *const SIGNAL =
    "0000000000"
    "1010011010"            /* basış: sıçrama */
    "1111111111111111111111111111111111111111"
    "0101100100"            /* bırakış: sıçrama */
    "0000000000000000000000000000000000000000";

int main(void)
{
    debounce_t btn;
    debounce_init(&btn, 20u, 0u);       /* 20 ms kararlı kalmalı */

    int raw_edges = 0, pressed = 0, released = 0;
    char prev = '0';

    for (int ms = 0; SIGNAL[ms] != '\0'; ms++) {
        int raw = SIGNAL[ms] == '1';
        if (SIGNAL[ms] == '1' && prev == '0') {
            raw_edges++;                /* süzülmemiş 0 -> 1 geçişi */
        }
        prev = SIGNAL[ms];

        debounce_event_t ev = debounce_update(&btn, raw);
        if (ev == DEBOUNCE_PRESSED) {
            printf("%3d ms: PRESSED\n", ms);
            pressed++;
        } else if (ev == DEBOUNCE_RELEASED) {
            printf("%3d ms: RELEASED\n", ms);
            released++;
        }
    }

    printf("ham 0->1 geçişi: %d, süzülmüş basış: %d, bırakış: %d\n", raw_edges, pressed, released);
    int ok = (pressed == 1 && released == 1);
    printf("%s\n", ok ? "Geçti." : "BAŞARISIZ");
    return !ok;
}
