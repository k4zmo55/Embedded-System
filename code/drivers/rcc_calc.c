/*
 * rcc_calc.c — Saat hesapları (Bölüm 14, 15). Donanıma dokunmaz.
 *
 * Aynı kod kartta (rcc_init, rcc_get_clocks) ve host'ta birim testlerinde
 * (code/14_rcc/lab/clock_test.c, code/15_gpio/lab/rcc_config_test.c) çalışır.
 */
#include "rcc.h"
#include "stm32f407xx.h"

#define SYSCLK_MAX   168000000u
#define PCLK1_MAX     42000000u
#define PCLK2_MAX     84000000u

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

static int is_ahb_div(uint32_t d)
{
    return d == 1u || d == 2u || d == 4u || d == 8u || d == 16u ||
           d == 64u || d == 128u || d == 256u || d == 512u;
}

static int is_apb_div(uint32_t d)
{
    return d == 1u || d == 2u || d == 4u || d == 8u || d == 16u;
}

rcc_status_t rcc_config_check(const rcc_config_t *cfg, rcc_clocks_t *clk)
{
    if (!is_ahb_div(cfg->ahb_div) || !is_apb_div(cfg->apb1_div) || !is_apb_div(cfg->apb2_div)) {
        return RCC_ERR_CONFIG;
    }

    if (cfg->sysclk == RCC_SYSCLK_HSI) {
        clk->sysclk = RCC_HSI_HZ;
    } else if (cfg->sysclk == RCC_SYSCLK_HSE) {
        clk->sysclk = RCC_HSE_HZ;
    } else if (cfg->sysclk == RCC_SYSCLK_PLL) {
        uint32_t in = (cfg->pll_src == RCC_PLLSRC_HSE) ? RCC_HSE_HZ : RCC_HSI_HZ;
        if (cfg->pll_m < 2u || cfg->pll_m > 63u || cfg->pll_n < 50u || cfg->pll_n > 432u ||
            cfg->pll_q < 2u || cfg->pll_q > 15u ||
            cfg->pll_p < 2u || cfg->pll_p > 8u || (cfg->pll_p & 1u)) {
            return RCC_ERR_CONFIG;                          /* register alanlarının sınırları */
        }
        uint32_t vin = in / cfg->pll_m;
        uint32_t vco = vin * cfg->pll_n;
        if (vin < 1000000u || vin > 2000000u || vco < 100000000u || vco > 432000000u) {
            return RCC_ERR_CONFIG;                          /* RM0090 7.3.2'deki aralıklar */
        }
        clk->sysclk = vco / cfg->pll_p;
    } else {
        return RCC_ERR_CONFIG;
    }

    clk->hclk  = clk->sysclk / cfg->ahb_div;
    clk->pclk1 = clk->hclk / cfg->apb1_div;
    clk->pclk2 = clk->hclk / cfg->apb2_div;

    if (clk->sysclk > SYSCLK_MAX || clk->pclk1 > PCLK1_MAX || clk->pclk2 > PCLK2_MAX) {
        return RCC_ERR_CONFIG;                              /* DS8626 Table 14 sınırları */
    }
    return RCC_OK;
}

/* RM0090 Table 11, 2,7-3,6 V: her 30 MHz bir bekleme durumu (0-30 -> 0 ... 150-168 -> 5) */
uint32_t rcc_flash_latency(uint32_t hclk)
{
    return (hclk == 0u) ? 0u : (hclk - 1u) / 30000000u;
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
