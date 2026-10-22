/*
 * gpio.c — GPIO sürücüsü (Bölüm 15).
 *
 * gpio_init: ayarı doğrular, portun saatini açar, sonra beş register'ın sadece bu pine
 * ait alanlarını değiştirir (oku-değiştir-yaz). Aynı porttaki diğer pinlere dokunulmaz.
 *
 * Derleme: rcc.c ile birlikte; -I../../drivers
 */
#include "gpio.h"
#include "rcc.h"

#define PORT_STRIDE   0x400u            /* GPIOA, GPIOB... arası (RM0090 Table 1) */
#define PORT_COUNT    9u                /* A..I */

/* GPIOx -> 0..8; geçersiz adres için -1 */
int gpio_port_index(const GPIO_TypeDef *port)
{
    uint32_t addr = (uint32_t)(uintptr_t)port;
    if (addr < GPIOA_BASE || (addr - GPIOA_BASE) % PORT_STRIDE != 0u) {
        return -1;
    }
    uint32_t idx = (addr - GPIOA_BASE) / PORT_STRIDE;
    return (idx < PORT_COUNT) ? (int)idx : -1;
}

gpio_status_t gpio_init(gpio_pin_t p, const gpio_config_t *cfg)
{
    int idx = gpio_port_index(p.port);
    if (idx < 0 || p.pin > 15u || cfg->af > 15u ||
        cfg->mode > GPIO_MODE_ANALOG || cfg->otype > GPIO_OTYPE_OPENDRAIN ||
        cfg->speed > GPIO_SPEED_VERYHIGH || cfg->pull > GPIO_PULL_DOWN) {
        return GPIO_ERR_PARAM;
    }

    rcc_enable((rcc_periph_t)(RCC_GPIOA + (uint32_t)idx));  /* GPIOxEN = 1 */

    GPIO_TypeDef *g = p.port;
    uint32_t pos2 = 2u * p.pin;                             /* 2 bitlik alanların konumu */

    /* AF numarasını moddan önce yaz: pin AF moduna geçtiği anda doğru birime bağlansın */
    if (cfg->mode == GPIO_MODE_AF) {
        uint32_t pos4 = 4u * (p.pin % 8u);                  /* AFRL: pin 0-7, AFRH: 8-15 */
        g->AFR[p.pin / 8u] = (g->AFR[p.pin / 8u] & ~(0xFu << pos4))
                           | ((uint32_t)cfg->af << pos4);   /* AFRy */
    }
    g->OTYPER  = (g->OTYPER & ~(1u << p.pin))
               | ((uint32_t)cfg->otype << p.pin);           /* OTy */
    g->OSPEEDR = (g->OSPEEDR & ~(3u << pos2))
               | ((uint32_t)cfg->speed << pos2);            /* OSPEEDRy */
    g->PUPDR   = (g->PUPDR & ~(3u << pos2))
               | ((uint32_t)cfg->pull << pos2);             /* PUPDRy */
    g->MODER   = (g->MODER & ~(3u << pos2))
               | ((uint32_t)cfg->mode << pos2);             /* MODERy: en son */
    return GPIO_OK;
}

void gpio_toggle(gpio_pin_t p)
{
    uint32_t mask = 1u << p.pin;
    /* ODR'yi oku, BSRR'ye yaz: diğer pinlerin ODR bitleri bu yazmadan etkilenmez */
    p.port->BSRR = (p.port->ODR & mask) ? (mask << 16) : mask;
}
