/*
 * port.h — Komut yorumlayıcısının donanıma dokunduğu her şey (Bölüm 6 mini proje).
 *
 * cmd.c sadece bu fonksiyonları çağırır; donanımı bilmez. İki gerçekleme var:
 *   port_host.c   : bilgisayarda, LED'leri ekrana yazar
 *   port_stm32.c  : kartta, PD12-PD15 LED'lerini GPIOD_BSRR ile sürer
 */
#ifndef PORT_H
#define PORT_H

#include <stdbool.h>
#include <stdint.h>

enum led { LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE, LED_COUNT };

void port_led_set(enum led led, bool on);
bool port_led_get(enum led led);
void port_delay_ms(uint32_t ms);
void port_puts(const char *s);          /* konsola metin yaz (kartta UART: Bölüm 23) */

#endif
