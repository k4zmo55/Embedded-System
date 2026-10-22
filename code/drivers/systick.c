/*
 * systick.c — SysTick ile milisaniye zaman tabanı (Bölüm 18).
 *
 * Ayar sırası (PM0214 4.5.5'teki öneri): sayacı durdur -> LOAD -> VAL'i sıfırla -> CTRL.
 * LOAD ve VAL'in reset değeri belirsizdir; VAL'e yazmak onu sıfırlar ve ilk periyot tam olur.
 *
 * Derleme: rcc.c, rcc_calc.c, nvic.c ile birlikte; -I../../drivers
 */
#include "systick.h"
#include "cm4.h"
#include "nvic.h"
#include "rcc.h"
#include "stm32f407xx.h"

static volatile uint32_t s_ms;          /* ISR yazar, herkes okur: 32 bit tek LDR ile okunur */
static uint32_t s_ms_per_tick = 1u;
static systick_hook_t s_hook;

systick_status_t systick_init(const systick_config_t *cfg)
{
    rcc_clocks_t clk;
    uint32_t reload;

    if (cfg->priority > NVIC_PRIO_LOWEST) {
        return SYSTICK_ERR_PARAM;
    }
    rcc_get_clocks(&clk);
    systick_status_t st = systick_reload_for(clk.hclk, cfg->clock, cfg->tick_hz, &reload);
    if (st != SYSTICK_OK) {
        return st;                                          /* donanıma dokunmadan */
    }

    SysTick->CTRL = 0u;                                     /* ENABLE = 0: önce durdur */
    s_ms_per_tick = 1000u / cfg->tick_hz;
    s_hook = cfg->on_tick;
    (void)nvic_set_priority(SysTick_IRQn, cfg->priority);   /* SHPR3, PRI_15 */

    SysTick->LOAD = reload;                                 /* RELOAD = N - 1 */
    SysTick->VAL  = 0u;                                     /* CURRENT = 0, COUNTFLAG = 0 */
    SysTick->CTRL = ((uint32_t)cfg->clock << 2)             /* CLKSOURCE */
                  | SysTick_CTRL_TICKINT_Msk                /* TICKINT = 1: kesme */
                  | SysTick_CTRL_ENABLE_Msk;                /* ENABLE = 1 */
    return SYSTICK_OK;
}

void SysTick_Handler(void)
{
    s_ms += s_ms_per_tick;
    if (s_hook) {
        s_hook();
    }
}

uint32_t systick_ms(void)
{
    return s_ms;
}

/* En az ms bekler. Çözünürlük bir tick'tir: ilk tick hemen gelebileceği için bir tick fazla. */
void systick_delay_ms(uint32_t ms)
{
    uint32_t start = s_ms;
    while ((uint32_t)(s_ms - start) < ms + s_ms_per_tick) {
        __WFI();                                            /* bir sonraki kesmeye kadar uyu */
    }
}
