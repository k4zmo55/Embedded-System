/*
 * gpio.h — GPIO sürücüsü (Bölüm 15).
 *
 * Bir pin {port, numara} çiftiyle tanınır: gpio_pin_t. Ayarı bir gpio_config_t struct'ıdır;
 * enum'ların 0 değeri reset durumuna eşittir, bu yüzden yazılmayan alanlar güvenli
 * varsayılanı alır:
 *
 *   const gpio_config_t led = { .mode = GPIO_MODE_OUTPUT };   // push-pull, düşük hız, pull yok
 *   gpio_init(LED_GREEN, &led);
 *   gpio_write(LED_GREEN, 1);
 *
 * gpio_init portun saatini kendisi açar (rcc_enable). Okuma/yazma fonksiyonları inline:
 * register erişimi kadar hızlıdır.
 *
 * Derleme: gpio.c ve rcc.c projeye eklenir; -I../../drivers
 */
#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#include "stm32f407xx.h"

typedef struct {
    GPIO_TypeDef *port;             /* GPIOA ... GPIOI */
    uint8_t pin;                    /* 0..15 */
} gpio_pin_t;

typedef enum {                      /* MODER kodlarıyla aynı (RM0090 8.4.1) */
    GPIO_MODE_INPUT  = 0,
    GPIO_MODE_OUTPUT = 1,
    GPIO_MODE_AF     = 2,
    GPIO_MODE_ANALOG = 3
} gpio_mode_t;

typedef enum {                      /* OTYPER (8.4.2) */
    GPIO_OTYPE_PUSHPULL  = 0,
    GPIO_OTYPE_OPENDRAIN = 1
} gpio_otype_t;

typedef enum {                      /* OSPEEDR (8.4.3) */
    GPIO_SPEED_LOW      = 0,
    GPIO_SPEED_MEDIUM   = 1,
    GPIO_SPEED_HIGH     = 2,
    GPIO_SPEED_VERYHIGH = 3
} gpio_speed_t;

typedef enum {                      /* PUPDR (8.4.4) */
    GPIO_PULL_NONE = 0,
    GPIO_PULL_UP   = 1,
    GPIO_PULL_DOWN = 2
} gpio_pull_t;

typedef struct {
    gpio_mode_t  mode;
    gpio_otype_t otype;
    gpio_speed_t speed;
    gpio_pull_t  pull;
    uint8_t      af;                /* 0..15, sadece GPIO_MODE_AF'de (DS8626 Table 9) */
} gpio_config_t;

typedef enum {
    GPIO_OK = 0,
    GPIO_ERR_PARAM                  /* geçersiz pin, port veya alan değeri */
} gpio_status_t;

gpio_status_t gpio_init(gpio_pin_t p, const gpio_config_t *cfg);
void gpio_toggle(gpio_pin_t p);
int gpio_port_index(const GPIO_TypeDef *port);    /* GPIOA -> 0 ... GPIOI -> 8, geçersiz -> -1 */

static inline void gpio_write(gpio_pin_t p, int value)
{
    p.port->BSRR = value ? GPIO_BSRR_BS(p.pin) : GPIO_BSRR_BR(p.pin);   /* atomik */
}

static inline int gpio_read(gpio_pin_t p)
{
    return (int)((p.port->IDR >> p.pin) & 1u);                          /* IDRy */
}

#endif /* GPIO_H */
