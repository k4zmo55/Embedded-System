/*
 * counter.h — counter modülünün arayüzü (Bölüm 5.6).
 *
 * Başlık dosyasında sadece BİLDİRİM (declaration) olur, TANIM (definition) olmaz:
 *   extern uint32_t g_event_count;   bildirim: "bu değişken başka bir yerde var"
 *   void counter_add(uint32_t n);    fonksiyon bildirimi (prototip)
 */
#ifndef COUNTER_H
#define COUNTER_H

#include <stdint.h>

extern uint32_t g_event_count;      /* tanımı counter.c'de */

void     counter_add(uint32_t n);
uint32_t counter_peak(void);

#endif
