/*
 * debounce.h — Buton sıçramasını (bounce) süzen sayaç (Bölüm 15).
 *
 * Donanımdan bağımsızdır: ham okumayı alır, kararlı durumu ve kenarları verir.
 * debounce_update() sabit aralıkla (ör. her 1 ms) çağrılır. Ham değer "threshold" kez
 * art arda kararlı durumdan farklı okununca durum değişir.
 *
 *   debounce_t btn;
 *   debounce_init(&btn, 20u, 0);           // 20 ardışık okuma = 20 ms
 *   if (debounce_update(&btn, gpio_read(BUTTON_USER)) == DEBOUNCE_PRESSED) { ... }
 *
 * Derleme: debounce.c projeye eklenir. Host'ta da derlenir (code/15_gpio/lab/).
 */
#ifndef DEBOUNCE_H
#define DEBOUNCE_H

#include <stdint.h>

typedef enum {
    DEBOUNCE_NONE = 0,              /* değişiklik yok */
    DEBOUNCE_PRESSED,               /* kararlı 0 -> 1 */
    DEBOUNCE_RELEASED               /* kararlı 1 -> 0 */
} debounce_event_t;

typedef struct {
    uint8_t state;                  /* kararlı durum: 0 veya 1 */
    uint8_t count;                  /* farklı okumaların art arda sayısı */
    uint8_t threshold;              /* durum değişimi için gereken sayı */
} debounce_t;

void debounce_init(debounce_t *d, uint8_t threshold, uint8_t initial);
debounce_event_t debounce_update(debounce_t *d, int raw);

#endif /* DEBOUNCE_H */
