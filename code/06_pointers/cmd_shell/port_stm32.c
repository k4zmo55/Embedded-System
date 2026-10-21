/*
 * port_stm32.c — port.h'nin STM32F4DISCOVERY gerçeklemesi.
 *
 * LED'ler PD12 (yeşil), PD13 (turuncu), PD14 (kırmızı), PD15 (mavi).
 * Gecikme SysTick ile (Bölüm 5 mini projesi). Konsol henüz yok: UART Bölüm 21'de;
 * o zamana kadar port_puts hiçbir şey yapmaz.
 */
#include "port.h"

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)
#define GPIOD_BSRR    (*(volatile uint32_t *)0x40020C18u)

#define STK_CTRL      (*(volatile uint32_t *)0xE000E010u)
#define STK_LOAD      (*(volatile uint32_t *)0xE000E014u)
#define STK_VAL       (*(volatile uint32_t *)0xE000E018u)

#define HSI_HZ        16000000u
#define LED_PIN(l)    (12u + (uint32_t)(l))       /* LED_GREEN -> 12 ... LED_BLUE -> 15 */

static volatile uint32_t s_ticks;

void SysTick_Handler(void)
{
    s_ticks++;
}

void port_init(void)
{
    RCC_AHB1ENR |= (1u << 3);                      /* GPIODEN */
    (void)RCC_AHB1ENR;                             /* ES0182 2.2.13: saat açıldıktan sonra bekle */
    GPIOD_MODER = (GPIOD_MODER & ~(0xFFu << 24))   /* MODER12..15 temizle */
                | (0x55u << 24);                   /* 01: çıkış */
    STK_LOAD = HSI_HZ / 1000u - 1u;                /* 1 ms */
    STK_VAL  = 0u;
    STK_CTRL = (1u << 2) | (1u << 1) | (1u << 0);  /* CLKSOURCE | TICKINT | ENABLE */
}

void port_led_set(enum led led, bool on)
{
    GPIOD_BSRR = on ? (1u << LED_PIN(led)) : (1u << (LED_PIN(led) + 16u));
}

bool port_led_get(enum led led)
{
    return (GPIOD_ODR >> LED_PIN(led)) & 1u;
}

void port_delay_ms(uint32_t ms)
{
    uint32_t start = s_ticks;
    while ((s_ticks - start) < ms) {
    }
}

void port_puts(const char *s)
{
    (void)s;                                       /* Bölüm 21: UART'a yaz */
}
