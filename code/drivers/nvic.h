/*
 * nvic.h — Kesme denetleyicisi sürücüsü (Bölüm 16).
 *
 * Bir kesme IRQn_t numarasıyla tanınır (stm32f407xx.h; negatifler Cortex-M istisnaları).
 * Öncelik 0 (en yüksek) .. 15 (en düşük); register'a 4 bit sola kaydırılarak yazılır.
 * Öncelik gruplama varsayılanda kalır (PRIGROUP = 0): 16 seviye, alt öncelik yok.
 *
 *   const nvic_irq_config_t cfg = { .priority = 5, .enable = 1 };
 *   nvic_irq_init(TIM2_IRQn, &cfg);
 *
 * Derleme: nvic.c projeye eklenir; -I../../drivers
 */
#ifndef NVIC_H
#define NVIC_H

#include <stdint.h>
#include "stm32f407xx.h"

#define NVIC_PRIO_LOWEST   ((1u << NVIC_PRIO_BITS) - 1u)    /* 15 */
#define NVIC_IRQ_COUNT     82                               /* RM0090 Table 62 */

typedef struct {
    uint8_t priority;               /* 0..15; 0 = en yüksek (reset değeri) */
    uint8_t enable;                 /* 1: ayardan sonra kesmeyi aç; 0: kapalı bırak */
} nvic_irq_config_t;

typedef enum {
    NVIC_OK = 0,
    NVIC_ERR_PARAM                  /* geçersiz IRQ veya öncelik */
} nvic_status_t;

nvic_status_t nvic_irq_init(IRQn_t irq, const nvic_irq_config_t *cfg);
nvic_status_t nvic_set_priority(IRQn_t irq, uint32_t priority);
uint32_t nvic_get_priority(IRQn_t irq);

void nvic_enable(IRQn_t irq);
void nvic_disable(IRQn_t irq);
void nvic_set_pending(IRQn_t irq);
void nvic_clear_pending(IRQn_t irq);
int  nvic_is_pending(IRQn_t irq);
int  nvic_is_active(IRQn_t irq);

#endif /* NVIC_H */
