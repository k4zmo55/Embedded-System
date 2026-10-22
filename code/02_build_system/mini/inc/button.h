/*
 * button.h — kullanıcı butonu (B1, PA0) arayüzü (Bölüm 2 mini proje).
 * Buton basılıyken PA0 = 1; kart üzerinde pull-down direnci var (UM1472).
 */
#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

void     button_init(void);
uint32_t button_pressed(void);          /* basılıysa 1, değilse 0 */

#endif
