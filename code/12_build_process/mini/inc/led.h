/*
 * led.h — kart üzerindeki dört LED'in arayüzü (Bölüm 2).
 * LED'ler D portundadır: PD12 yeşil, PD13 turuncu, PD14 kırmızı, PD15 mavi (UM1472).
 */
#ifndef LED_H                   /* aynı başlık iki kez eklenirse içerik bir kez görülsün */
#define LED_H

#include <stdint.h>

#define LED_GREEN   12u         /* LD4 */
#define LED_ORANGE  13u         /* LD3 */
#define LED_RED     14u         /* LD5 */
#define LED_BLUE    15u         /* LD6 */

void led_init(void);
void led_on(uint32_t pin);
void led_off(uint32_t pin);
void led_toggle(uint32_t pin);

#endif
