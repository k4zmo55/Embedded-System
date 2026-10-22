/*
 * led.c — kart üzerindeki dört LED'in sürücüsü (Bölüm 2).
 * Register adresleri Bölüm 1'deki gibi elle yazılmıştır (RM0090).
 */
#include "led.h"

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

void led_init(void)
{
    RCC_AHB1ENR |= (1u << 3);           /* GPIODEN = 1: D portunun saatini aç */
    GPIOD_MODER &= ~(0xFFu << 24);      /* MODER12..MODER15 = 00 (temizle) */
    GPIOD_MODER |=  (0x55u << 24);      /* MODER12..MODER15 = 01: genel amaçlı çıkış */
}

void led_on(uint32_t pin)
{
    GPIOD_ODR |= (1u << pin);           /* ODRy = 1 */
}

void led_off(uint32_t pin)
{
    GPIOD_ODR &= ~(1u << pin);          /* ODRy = 0 */
}

void led_toggle(uint32_t pin)
{
    GPIOD_ODR ^= (1u << pin);           /* ODRy'yi tersle */
}
