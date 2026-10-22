/*
 * main.c — Bölüm 18 mini proje: farklı periyotlarda çalışan üç görevli süper döngü.
 *
 *   led     250 ms   yeşil LED yanıp söner
 *   button   10 ms   butonu okur (debounce: 2 okuma = 20 ms); her basışta mavi LED'i tersler
 *   status 1000 ms   turuncu LED'i tersler, çalışma süresini (saniye) sayar
 *
 * Zaman tabanı SysTick (1 ms). Görevler arasında işlemci uyur (WFI): bir sonraki SysTick
 * kesmesine kadar hiçbir şey yapmaz. GDB: print g_tasks, print g_uptime_s
 *
 *   make          superloop.elf
 *   make flash
 */
#include <stdint.h>
#include "board.h"
#include "cm4.h"
#include "debounce.h"
#include "gpio.h"
#include "rcc.h"
#include "sched.h"
#include "systick.h"

#define TASK_COUNT  (sizeof g_tasks / sizeof g_tasks[0])

uint32_t g_uptime_s;
static debounce_t s_button;

void SystemInit(void)
{
    SCB->CPACR |= (0xFu << 20);                         /* CP10, CP11 = 11: FPU */
    __DSB();
    __ISB();
    (void)rcc_init(&RCC_CONFIG_168MHZ);
}

static void led_task(void *ctx)
{
    (void)ctx;
    gpio_toggle(LED_GREEN);
}

static void button_task(void *ctx)
{
    (void)ctx;
    if (debounce_update(&s_button, gpio_read(BUTTON_USER)) == DEBOUNCE_PRESSED) {
        gpio_toggle(LED_BLUE);
    }
}

static void status_task(void *ctx)
{
    (void)ctx;
    g_uptime_s++;
    gpio_toggle(LED_ORANGE);
}

sched_task_t g_tasks[] = {
    { .name = "led",    .fn = led_task,    .period_ms = 250u },
    { .name = "button", .fn = button_task, .period_ms = 10u },
    { .name = "status", .fn = status_task, .period_ms = 1000u },
};

int main(void)
{
    const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };
    const gpio_config_t in  = { .mode = GPIO_MODE_INPUT };
    const systick_config_t tick = {
        .tick_hz  = 1000u,                              /* 1 ms */
        .clock    = SYSTICK_CLK_HCLK,
        .priority = 15u,                                /* en düşük: zaman tabanı bekleyebilir */
    };

    (void)gpio_init(LED_GREEN, &out);
    (void)gpio_init(LED_ORANGE, &out);
    (void)gpio_init(LED_BLUE, &out);
    (void)gpio_init(BUTTON_USER, &in);
    debounce_init(&s_button, 2u, 0u);                   /* 10 ms aralıkla 2 okuma = 20 ms */

    if (systick_init(&tick) != SYSTICK_OK) {
        gpio_write(LED_RED, 1);                         /* zaman tabanı yok: dur */
        for (;;) {
        }
    }

    sched_init(g_tasks, TASK_COUNT, systick_ms());
    for (;;) {
        sched_run(g_tasks, TASK_COUNT, systick_ms());
        __WFI();                                        /* bir sonraki tick'e kadar uyu */
    }
}
