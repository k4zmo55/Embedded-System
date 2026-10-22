/*
 * main.c — Bölüm 17 mini proje: kesmeyle buton sayacı ve uzun basış.
 *
 * İşlemci boşken uyur (WFI). B1'e basılınca EXTI0 kesmesi gelir; callback sadece bir bayrak
 * kurar ve hattı maskeler (sıçrama her kenarda yeni kesme üretmesin). Ana döngü uyanır:
 *   1. Butonu 1 ms aralıkla okur, debounce ile basışın gerçek olduğunu doğrular
 *   2. Bırakılana kadar süreyi ölçer
 *   3. Kısa basış: sayaç + 1, uzun basış (>= 1 s): sayaç = 0
 *   4. Hattı yeniden açar
 * Sayacın alt 4 biti LED'lerde ikilik gösterilir. g_stats: GDB ile kesme ve basış sayıları.
 *
 *   make          button_irq.elf
 *   make flash
 */
#include <stdint.h>
#include "board.h"
#include "cm4.h"
#include "debounce.h"
#include "exti.h"
#include "gpio.h"
#include "rcc.h"

#define DEBOUNCE_MS    20u
#define LONG_PRESS_MS  1000u
#define BUTTON_LINE    0u               /* PA0 -> EXTI0 */

typedef struct {
    uint32_t irqs;                      /* kaç kesme geldi */
    uint32_t presses;                   /* kaçı gerçek basıştı */
    uint32_t spurious;                  /* debounce'tan geçemeyenler */
} stats_t;

stats_t g_stats;
static volatile uint8_t s_button_irq;   /* callback -> ana döngü */
static uint32_t s_loops_per_ms;

void SystemInit(void)
{
    SCB->CPACR |= (0xFu << 20);                         /* CP10, CP11 = 11: FPU */
    __DSB();
    __ISB();
    (void)rcc_init(&RCC_CONFIG_168MHZ);
}

static void delay_ms(uint32_t ms)
{
    volatile uint32_t n = ms * s_loops_per_ms;
    while (n--) {
    }
}

/* ISR içinde çalışır: kısa tut */
static void on_button(uint32_t line, void *ctx)
{
    (void)ctx;
    exti_mask(line);                    /* sıçrama kesme yağmuruna dönmesin */
    g_stats.irqs++;
    s_button_irq = 1u;
}

static void leds_show(const gpio_pin_t *leds, uint32_t value)
{
    for (uint32_t i = 0; i < 4u; i++) {
        gpio_write(leds[i], (int)((value >> i) & 1u));
    }
}

/* Basış gerçekse bırakılana kadar geçen ms; sıçramaysa 0 */
static uint32_t measure_press(void)
{
    debounce_t d;
    debounce_init(&d, DEBOUNCE_MS, 0u);

    for (uint32_t ms = 0; ms < 2u * DEBOUNCE_MS; ms++) {   /* basış doğrulanana kadar */
        delay_ms(1u);
        if (debounce_update(&d, gpio_read(BUTTON_USER)) == DEBOUNCE_PRESSED) {
            uint32_t held = DEBOUNCE_MS;
            while (debounce_update(&d, gpio_read(BUTTON_USER)) != DEBOUNCE_RELEASED) {
                delay_ms(1u);
                held++;
            }
            return held;
        }
    }
    return 0u;                          /* 40 ms içinde kararlı 1 olmadı: sıçrama/gürültü */
}

int main(void)
{
    const gpio_pin_t leds[4] = { LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE };
    const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };
    const gpio_config_t in  = { .mode = GPIO_MODE_INPUT };          /* kartta pull-down var */
    const exti_config_t button = {
        .trigger  = EXTI_TRIGGER_RISING,                            /* basınca 0 -> 1 */
        .priority = 12u,                                            /* düşük öncelik */
        .callback = on_button,
    };

    rcc_clocks_t clk;
    rcc_get_clocks(&clk);
    s_loops_per_ms = clk.hclk / 1000u / 6u;                         /* kaba; Bölüm 18: SysTick */

    for (uint32_t i = 0; i < 4u; i++) {
        (void)gpio_init(leds[i], &out);
    }
    (void)gpio_init(BUTTON_USER, &in);
    (void)exti_init(BUTTON_USER, &button);

    uint32_t counter = 0;
    for (;;) {
        while (!s_button_irq) {
            __WFI();                                                /* kesmeye kadar uyu */
        }
        s_button_irq = 0u;

        uint32_t held = measure_press();
        if (held == 0u) {
            g_stats.spurious++;
        } else {
            g_stats.presses++;
            counter = (held >= LONG_PRESS_MS) ? 0u : counter + 1u;
            leds_show(leds, counter);
        }
        exti_unmask(BUTTON_LINE);                                   /* PR0 sil, kesmeyi aç */
    }
}
