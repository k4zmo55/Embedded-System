/*
 * main.c — Bölüm 14 mini proje: saat değişimini LED'le görmek.
 *
 * Aynı bekleme döngüsüyle yeşil LED önce HSI'da (16 MHz) 5 kez yanıp söner, sonra
 * rcc_init_168mhz() çağrılır ve aynı döngü 168 MHz'de çalışır: LED belirgin şekilde hızlanır.
 * Saat ayarı başarısız olursa kırmızı LED yanar ve program HSI ile devam eder.
 * Hesaplanan saatler g_clocks'ta: GDB'de "print g_clocks".
 *
 *   make          rcc_demo.elf
 *   make flash
 */
#include <stdint.h>
#include "stm32f407xx.h"
#include "rcc.h"

#define LED_GREEN   12u
#define LED_RED     14u

rcc_clocks_t g_clocks;

static void delay(volatile uint32_t n)
{
    while (n--) {
    }
}

static void leds_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;                /* GPIODEN = 1 */
    (void)RCC->AHB1ENR;                                     /* errata 2.2.13 */
    GPIOD->MODER = (GPIOD->MODER & ~(GPIO_MODER_Msk(LED_GREEN) | GPIO_MODER_Msk(LED_RED)))
                 | (GPIO_MODER_OUTPUT << GPIO_MODER_Pos(LED_GREEN))  /* MODER12 = 01 */
                 | (GPIO_MODER_OUTPUT << GPIO_MODER_Pos(LED_RED));   /* MODER14 = 01 */
}

static void toggle_green(void)
{
    GPIOD->ODR ^= (1u << LED_GREEN);                        /* ODR12'yi tersle */
}

int main(void)
{
    leds_init();

    rcc_get_clocks(&g_clocks);                              /* 16 MHz: HSI */
    for (int i = 0; i < 10; i++) {                          /* 5 kez yan-sön */
        toggle_green();
        delay(400000u);
    }

    if (rcc_init_168mhz() != RCC_OK) {
        GPIOD->BSRR = GPIO_BSRR_BS(LED_RED);                /* hata: kırmızı yan */
    }
    rcc_get_clocks(&g_clocks);                              /* 168 MHz: PLL */

    for (;;) {
        toggle_green();
        delay(400000u);                                     /* aynı döngü, ~10 kat hızlı */
    }
}
