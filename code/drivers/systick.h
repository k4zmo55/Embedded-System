/*
 * systick.h — SysTick ile milisaniye zaman tabanı (Bölüm 18).
 *
 *   const systick_config_t cfg = { .tick_hz = 1000, .clock = SYSTICK_CLK_HCLK, .priority = 15 };
 *   systick_init(&cfg);
 *
 *   uint32_t t0 = systick_ms();
 *   if (systick_elapsed(t0, 500)) { ... }      // bloklamayan; 49,7 günlük taşmaya dayanıklı
 *   systick_delay_ms(10);                      // bloklayan; beklerken uyur (WFI)
 *
 * Kesme frekansı (tick_hz) 1000'i tam bölmelidir (1000, 500, 100, 10 ...): sayaç her kesmede
 * 1000 / tick_hz ms artar. Saat frekansı rcc_get_clocks()'tan okunur: saati değiştirdikten
 * sonra systick_init yeniden çağrılmalıdır.
 *
 * Derleme: systick.c, rcc.c, rcc_calc.c, nvic.c projeye eklenir; -I../../drivers
 */
#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>

typedef enum {                      /* STK_CTRL CLKSOURCE kodlarıyla aynı */
    SYSTICK_CLK_HCLK_DIV8 = 0,      /* reset değeri: HCLK / 8 (RM0090 7.2) */
    SYSTICK_CLK_HCLK      = 1       /* işlemci saati */
} systick_clk_t;

typedef void (*systick_hook_t)(void);

typedef struct {
    uint32_t       tick_hz;         /* kesme frekansı; 1000'i tam bölmeli */
    systick_clk_t  clock;
    uint8_t        priority;        /* NVIC önceliği 0..15 */
    systick_hook_t on_tick;         /* her kesmede ISR içinden; NULL olabilir */
} systick_config_t;

typedef enum {
    SYSTICK_OK = 0,
    SYSTICK_ERR_PARAM,              /* tick_hz 0 veya 1000'i bölmüyor, öncelik > 15 */
    SYSTICK_ERR_RANGE,              /* gereken RELOAD 24 bite sığmıyor */
    SYSTICK_ERR_INEXACT             /* saat tick_hz'e tam bölünmüyor: zaman kayar */
} systick_status_t;

systick_status_t systick_init(const systick_config_t *cfg);
uint32_t systick_ms(void);
void systick_delay_ms(uint32_t ms);

/* start'tan bu yana en az ms geçti mi? İşaretsiz çıkarma sayaç taşmasına dayanıklıdır. */
static inline int systick_elapsed(uint32_t start, uint32_t ms)
{
    return (uint32_t)(systick_ms() - start) >= ms;
}

/* Donanımsız hesap (host'ta test edilebilir): saat kaynağı ve frekanstan RELOAD değeri */
static inline systick_status_t systick_reload_for(uint32_t hclk, systick_clk_t clock,
                                                  uint32_t tick_hz, uint32_t *reload)
{
    if (tick_hz == 0u || 1000u % tick_hz != 0u) {
        return SYSTICK_ERR_PARAM;
    }
    uint32_t src = (clock == SYSTICK_CLK_HCLK) ? hclk : hclk / 8u;
    if (src % tick_hz != 0u) {
        return SYSTICK_ERR_INEXACT;
    }
    uint32_t n = src / tick_hz;                 /* bir periyottaki saat çevrimi */
    if (n < 2u || n - 1u > 0x00FFFFFFu) {
        return SYSTICK_ERR_RANGE;               /* PM0214 4.5.2: RELOAD 1..0xFFFFFF */
    }
    *reload = n - 1u;                           /* N çevrim için RELOAD = N - 1 */
    return SYSTICK_OK;
}

#endif /* SYSTICK_H */
