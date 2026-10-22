/*
 * rcc_calc.c — Register değerlerinden saat frekanslarını hesaplar (Bölüm 14).
 *
 * Bölüm 14'teki sürüm (dondurulmuş). Bölüm 15'te genelleştirilmiş hali: code/drivers/
 *
 * Donanıma dokunmaz: aynı kod kartta rcc_get_clocks() içinde, host'ta da birim
 * testinde (code/14_rcc/lab/clock_test.c) çalışır.
 */
#include "rcc.h"
#include "stm32f407xx.h"

/* HPRE (4 bit): 0xxx -> 1, 1000 -> 2, 1001 -> 4 ... 1111 -> 512 (RM0090 7.3.3) */
static uint32_t ahb_div(uint32_t hpre)
{
    static const uint16_t div[8] = { 2u, 4u, 8u, 16u, 64u, 128u, 256u, 512u };
    return (hpre & 0x8u) ? div[hpre & 0x7u] : 1u;
}

/* PPRE (3 bit): 0xx -> 1, 100 -> 2, 101 -> 4, 110 -> 8, 111 -> 16 */
static uint32_t apb_div(uint32_t ppre)
{
    return (ppre & 0x4u) ? (2u << (ppre & 0x3u)) : 1u;
}

void rcc_clocks_from_regs(uint32_t cfgr, uint32_t pllcfgr, rcc_clocks_t *clk)
{
    uint32_t sws = (cfgr & RCC_CFGR_SWS_Msk) >> RCC_CFGR_SWS_Pos;

    if (sws == RCC_CFGR_SW_HSE) {
        clk->sysclk = RCC_HSE_HZ;
    } else if (sws == RCC_CFGR_SW_PLL) {
        uint32_t in = (pllcfgr & RCC_PLLCFGR_PLLSRC_Msk) ? RCC_HSE_HZ : RCC_HSI_HZ;
        uint32_t m  = (pllcfgr & RCC_PLLCFGR_PLLM_Msk) >> RCC_PLLCFGR_PLLM_Pos;
        uint32_t n  = (pllcfgr & RCC_PLLCFGR_PLLN_Msk) >> RCC_PLLCFGR_PLLN_Pos;
        uint32_t p  = 2u * (((pllcfgr & RCC_PLLCFGR_PLLP_Msk) >> RCC_PLLCFGR_PLLP_Pos) + 1u);
        uint32_t vco = in / m * n;                      /* önce böl: taşma olmasın */
        clk->sysclk = vco / p;
    } else {
        clk->sysclk = RCC_HSI_HZ;                       /* reset değeri */
    }

    clk->hclk  = clk->sysclk / ahb_div((cfgr & RCC_CFGR_HPRE_Msk) >> RCC_CFGR_HPRE_Pos);
    clk->pclk1 = clk->hclk / apb_div((cfgr & RCC_CFGR_PPRE1_Msk) >> RCC_CFGR_PPRE1_Pos);
    clk->pclk2 = clk->hclk / apb_div((cfgr & RCC_CFGR_PPRE2_Msk) >> RCC_CFGR_PPRE2_Pos);
}
