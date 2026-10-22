/*
 * board.h — STM32F4DISCOVERY (MB997) kartının pinleri (Bölüm 15).
 *
 * Sürücüler "hangi pin" bilgisini bilmez; uygulama da register adresi bilmez.
 * Karta özgü her şey burada: başka bir kartta sadece bu dosya değişir.
 *
 * Kaynak: UM1472 Rev 9, Bölüm 7.5 (LED'ler), 7.6 (butonlar); MB997 şematiği.
 */
#ifndef BOARD_H
#define BOARD_H

#include "gpio.h"

/* Kullanıcı LED'leri: 1 = yanık (pin -> direnç -> LED -> GND) */
#define LED_GREEN    ((gpio_pin_t){ GPIOD, 12u })   /* LD4 */
#define LED_ORANGE   ((gpio_pin_t){ GPIOD, 13u })   /* LD3 */
#define LED_RED      ((gpio_pin_t){ GPIOD, 14u })   /* LD5 */
#define LED_BLUE     ((gpio_pin_t){ GPIOD, 15u })   /* LD6 */

/* Kullanıcı butonu B1: basılıyken 1 (kartta 220 kΩ aşağı çekme direnci var) */
#define BUTTON_USER  ((gpio_pin_t){ GPIOA, 0u })

#endif /* BOARD_H */
