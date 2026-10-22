/*
 * main.c — Bölüm 15 mini proje: butonla LED modları arasında geçiş.
 *
 * Her B1 basışı bir sonraki moda geçer:
 *   KAPALI -> YESIL (yeşil yanıp söner) -> DONEN (LED'ler sırayla döner) -> HEPSI -> KAPALI ...
 *
 * Katmanlar: uygulama (bu dosya) -> board.h (hangi pin) -> gpio/rcc/debounce sürücüleri
 * -> stm32f407xx.h (register'lar). Bu dosyada tek bir register adresi yok.
 *
 * Zaman tabanı kaba bir bekleme döngüsü (1 ms); Bölüm 18'de SysTick ile değişecek.
 *
 *   make          led_modes.elf
 *   make flash
 */
#include <stdint.h>
#include "board.h"
#include "gpio.h"
#include "rcc.h"
#include "debounce.h"

#define SCB_CPACR      (*(volatile uint32_t *)0xE000ED88u)
#define STEP_MS        250u             /* animasyon adımı */
#define DEBOUNCE_MS    20u              /* buton 20 ms kararlı kalmalı */

typedef enum {
    MODE_OFF = 0,
    MODE_GREEN,
    MODE_CHASE,
    MODE_ALL,
    MODE_COUNT                          /* mod sayısı: sona eklenen her mod otomatik sayılır */
} led_mode_t;

static uint32_t s_loops_per_ms;

/* Startup main'den önce çağırır (Bölüm 13.3): FPU ve 168 MHz */
void SystemInit(void)
{
    SCB_CPACR |= (0xFu << 20);                          /* CP10, CP11 = 11: FPU */
    __asm__ volatile("dsb\n\tisb");
    (void)rcc_init(&RCC_CONFIG_168MHZ);                 /* başarısızsa HSI ile devam */
}

static void delay_ms(uint32_t ms)
{
    volatile uint32_t n = ms * s_loops_per_ms;
    while (n--) {
    }
}

static void leds_off(const gpio_pin_t *leds)
{
    for (uint32_t i = 0; i < 4u; i++) {
        gpio_write(leds[i], 0);
    }
}

/* Bir animasyon adımı: step her STEP_MS'de bir artar */
static void show(led_mode_t mode, uint32_t step, const gpio_pin_t *leds)
{
    switch (mode) {
    case MODE_GREEN:
        gpio_toggle(leds[0]);
        break;
    case MODE_CHASE:
        leds_off(leds);
        gpio_write(leds[step % 4u], 1);
        break;
    case MODE_ALL:
        for (uint32_t i = 0; i < 4u; i++) {
            gpio_write(leds[i], (int)(step & 1u));
        }
        break;
    case MODE_OFF:
    default:
        leds_off(leds);
        break;
    }
}

int main(void)
{
    const gpio_pin_t leds[4] = { LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE };
    const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };     /* push-pull, düşük hız */
    const gpio_config_t in  = { .mode = GPIO_MODE_INPUT };      /* kartta dış pull-down var */

    rcc_clocks_t clk;
    rcc_get_clocks(&clk);
    s_loops_per_ms = clk.hclk / 1000u / 6u;             /* döngü başına ~6 çevrim (kaba) */

    for (uint32_t i = 0; i < 4u; i++) {
        (void)gpio_init(leds[i], &out);
    }
    (void)gpio_init(BUTTON_USER, &in);

    debounce_t button;
    debounce_init(&button, DEBOUNCE_MS, (uint8_t)gpio_read(BUTTON_USER));

    led_mode_t mode = MODE_OFF;
    uint32_t ms = 0, step = 0;

    for (;;) {
        delay_ms(1u);

        if (debounce_update(&button, gpio_read(BUTTON_USER)) == DEBOUNCE_PRESSED) {
            mode = (led_mode_t)((mode + 1u) % MODE_COUNT);      /* sonraki mod */
            ms = 0;
            step = 0;
            leds_off(leds);
        }

        if (++ms >= STEP_MS) {
            ms = 0;
            show(mode, step++, leds);
        }
    }
}
