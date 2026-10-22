/*
 * rcc.h — Saat sürücüsü (Bölüm 14).
 *
 * Bölüm 14'teki sürüm (dondurulmuş). Bölüm 15'te genelleştirilmiş hali: code/drivers/
 *
 *   rcc_init_168mhz()       HSE 8 MHz + PLL ile SYSCLK = HCLK = 168 MHz,
 *                           PCLK1 = 42 MHz, PCLK2 = 84 MHz, USB için 48 MHz
 *   rcc_get_clocks()        register'lardan o anki saatleri hesaplar
 *   rcc_clocks_from_regs()  aynı hesap, register değerleri parametre olarak
 *                           (donanımsız; host'ta test edilebilir, rcc_calc.c)
 *   rcc_mco2_sysclk()       SYSCLK / bölen'i PC9 (MCO2) pinine verir
 *
 * Derleme: rcc.c ve rcc_calc.c projeye eklenir; -I../../drivers
 */
#ifndef RCC_H
#define RCC_H

#include <stdint.h>

#define RCC_HSI_HZ   16000000u      /* iç RC osilatör */
#define RCC_HSE_HZ    8000000u      /* kartta X2 kristali (UM1472 7.11) */

typedef struct {
    uint32_t sysclk;                /* çekirdeğin saat kaynağı */
    uint32_t hclk;                  /* AHB: çekirdek, bellek, GPIO, DMA */
    uint32_t pclk1;                 /* APB1: USART2, I2C, TIM2..7 */
    uint32_t pclk2;                 /* APB2: USART1, SPI1, TIM1, ADC */
} rcc_clocks_t;

typedef enum {
    RCC_OK = 0,
    RCC_ERR_HSE,                    /* HSE hazır olmadı (kristal yok/bozuk) */
    RCC_ERR_PLL,                    /* PLL kilitlenmedi */
    RCC_ERR_SWITCH                  /* saat kaynağı değişmedi */
} rcc_status_t;

rcc_status_t rcc_init_168mhz(void);
void rcc_get_clocks(rcc_clocks_t *clk);
void rcc_clocks_from_regs(uint32_t cfgr, uint32_t pllcfgr, rcc_clocks_t *clk);
void rcc_mco2_sysclk(uint32_t div);

#endif /* RCC_H */
