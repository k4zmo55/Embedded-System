/*
 * swier.c — Lab 17.3 çözümü: EXTI sürücüsünü buton olmadan, yazılımla tetikleyerek denemek.
 *
 * PA1 hattı (EXTI1) ayarlanır ama pine hiçbir şey bağlı değildir. Ana döngü EXTI_SWIER'e
 * yazarak kesmeyi kendisi üretir; callback turuncu LED'i tersler ve sayar. Pinin kendisi
 * değişmediği için kenar seçimi önemsiz: SWIER her durumda PR1'i kurar.
 *
 *   make swier.elf
 *   make flash PROG=swier
 */
#include <stdint.h>
#include "board.h"
#include "exti.h"
#include "gpio.h"

#define TEST_PIN   ((gpio_pin_t){ GPIOA, 1u })

volatile uint32_t g_callbacks;

static void on_line(uint32_t line, void *ctx)
{
    (void)line;
    (void)ctx;
    g_callbacks++;
    gpio_toggle(LED_ORANGE);
}

int main(void)
{
    const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };
    const gpio_config_t in  = { .mode = GPIO_MODE_INPUT, .pull = GPIO_PULL_DOWN };
    const exti_config_t cfg = { .trigger = EXTI_TRIGGER_RISING, .priority = 10u,
                                .callback = on_line };

    (void)gpio_init(LED_ORANGE, &out);
    (void)gpio_init(TEST_PIN, &in);
    (void)exti_init(TEST_PIN, &cfg);

    for (;;) {
        for (volatile uint32_t n = 0; n < 1000000u; n++) {
        }
        exti_trigger_sw(1u);            /* SWIER1 = 1 -> PR1 -> EXTI1_IRQHandler -> on_line */
    }
}
