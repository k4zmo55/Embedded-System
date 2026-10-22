/*
 * button.c — kullanıcı butonu (B1, PA0) sürücüsü (Bölüm 2 mini proje).
 * Register adresleri RM0090'dan: GPIOA taban adresi 0x4002 0000, IDR ofseti 0x10.
 */
#include "button.h"

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOA_MODER   (*(volatile uint32_t *)0x40020000u)
#define GPIOA_IDR     (*(volatile uint32_t *)0x40020010u)

void button_init(void)
{
    RCC_AHB1ENR |= (1u << 0);           /* GPIOAEN = 1: A portunun saatini aç */
    GPIOA_MODER &= ~(3u << 0);          /* MODER0[1:0] = 00: giriş */
}

uint32_t button_pressed(void)
{
    return GPIOA_IDR & 1u;              /* IDR0: PA0'ın o anki seviyesi */
}
