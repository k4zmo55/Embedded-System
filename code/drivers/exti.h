/*
 * exti.h — Harici kesme (EXTI) sürücüsü (Bölüm 17).
 *
 * Bir GPIO pininin kenarında kesme üretir. Sürücü kesme işleyicilerinin (EXTI0..4,
 * EXTI9_5, EXTI15_10) sahibidir: hangi hattın tetiklendiğini bulur, bayrağı temizler ve
 * uygulamanın verdiği geri çağırma (callback) fonksiyonunu çağırır.
 *
 *   static void on_button(uint32_t line, void *ctx) { ... }   // ISR içinde çalışır: kısa!
 *
 *   const exti_config_t cfg = {
 *       .trigger  = EXTI_TRIGGER_RISING,
 *       .priority = 12,
 *       .callback = on_button,
 *   };
 *   exti_init(BUTTON_USER, &cfg);
 *
 * Kısıt: 16 hattın her biri tek bir porta bağlanabilir (PA0 ve PB0 aynı anda olmaz).
 *
 * Derleme: exti.c, gpio.c, nvic.c, rcc.c projeye eklenir; -I../../drivers
 */
#ifndef EXTI_H
#define EXTI_H

#include <stdint.h>
#include "gpio.h"
#include "stm32f407xx.h"

#define EXTI_GPIO_LINES   16u

typedef enum {                      /* RTSR ve FTSR bitleri */
    EXTI_TRIGGER_NONE    = 0,
    EXTI_TRIGGER_RISING  = 1,
    EXTI_TRIGGER_FALLING = 2,
    EXTI_TRIGGER_BOTH    = 3
} exti_trigger_t;

typedef void (*exti_callback_t)(uint32_t line, void *ctx);

typedef struct {
    exti_trigger_t  trigger;
    uint8_t         priority;       /* NVIC önceliği 0..15 */
    exti_callback_t callback;       /* ISR içinden çağrılır; NULL olabilir */
    void           *ctx;            /* callback'e aynen verilir */
} exti_config_t;

typedef enum {
    EXTI_OK = 0,
    EXTI_ERR_PARAM,                 /* geçersiz pin veya ayar */
    EXTI_ERR_BUSY                   /* hat başka bir porta bağlı */
} exti_status_t;

exti_status_t exti_init(gpio_pin_t pin, const exti_config_t *cfg);
void exti_deinit(uint32_t line);
void exti_mask(uint32_t line);      /* kesmeyi geçici durdur (IMR = 0) */
void exti_unmask(uint32_t line);    /* bekleyeni sil, kesmeyi aç */
void exti_trigger_sw(uint32_t line);

/* Donanımsız yardımcılar (host'ta test edilebilir) */

/* Hat -> NVIC kesmesi: 0..4 kendi vektörü, 5..9 ve 10..15 ortak (RM0090 Table 62) */
static inline IRQn_t exti_irq_of_line(uint32_t line)
{
    if (line <= 4u) {
        return (IRQn_t)((uint32_t)EXTI0_IRQn + line);    /* EXTI0..4 = IRQ 6..10 */
    }
    return (line <= 9u) ? EXTI9_5_IRQn : EXTI15_10_IRQn;
}

/* Hat -> SYSCFG_EXTICR[n] ve alan konumu: her register 4 hat, hat başına 4 bit */
static inline uint32_t exti_cr_index(uint32_t line) { return line / 4u; }
static inline uint32_t exti_cr_shift(uint32_t line) { return 4u * (line % 4u); }

#endif /* EXTI_H */
