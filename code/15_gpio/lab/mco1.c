/*
 * mco1.c — Lab 15.1 çözümü: HSE'yi MCO1 (PA8) pininden vermek, pin ayarı gpio_init ile.
 *
 * Bölüm 14.8'de MCO2'nin pinini beş register satırıyla elle ayarlamıştık. Burada aynı iş
 * tek bir yapılandırma struct'ıyla yapılıyor. PA8'de 8 MHz (HSE) görülmeli.
 *
 *   make mco1.elf
 *   make flash PROG=mco1
 */
#include "gpio.h"
#include "rcc.h"

#define MCO1_PIN   ((gpio_pin_t){ GPIOA, 8u })

int main(void)
{
    const gpio_config_t mco = {
        .mode  = GPIO_MODE_AF,
        .speed = GPIO_SPEED_VERYHIGH,       /* 8 MHz kare dalga: kenarlar keskin olsun */
        .af    = 0u,                        /* AF0: MCO1 (DS8626 Table 9) */
    };

    RCC->CR |= RCC_CR_HSEON_Msk;                            /* HSEON = 1 */
    while (!(RCC->CR & RCC_CR_HSERDY_Msk)) {                /* deneme programı: kısa yol */
    }
    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_MCO1_Msk | RCC_CFGR_MCO1PRE_Msk))
              | (0x2u << RCC_CFGR_MCO1_Pos);                /* MCO1 = 10: HSE, bölme yok */

    (void)gpio_init(MCO1_PIN, &mco);

    for (;;) {
    }
}
