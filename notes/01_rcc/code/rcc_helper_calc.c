/*
 * rcc_helper_calc.c — RCC yardımcılarının donanıma dokunmayan kısmı.
 *
 * Kartta ve host'ta aynı derlenir. Test: notes/01_rcc/code/test/rcc_helper_test.c
 *   mingw32-make test
 *
 * Sınırlar: DS8626 Rev 12, Table 36 "Main PLL characteristics" (s. 106-107)
 *           RM0090 Rev 22, 7.3.2 RCC_PLLCFGR (M 2..63, N 50..432, P 2/4/6/8, Q 2..15)
 */
#include "rcc_helper.h"
#include "stm32f407xx.h"         /* sadece bit tanımları; register erişimi yok */

#define VCO_IN_MIN     1000000u
#define VCO_IN_MAX     2000000u
#define VCO_MIN      100000000u
#define VCO_MAX      432000000u
#define USB_HZ        48000000u
#define SYSCLK_MAX   168000000u         /* DS8626: fHCLK en çok 168 MHz */

/* ------------------------------------------------------------------ */
/* PLL                                                                 */
/* ------------------------------------------------------------------ */

/* Puan: USB tam 48 MHz ise +1000, VCO girişi 2 MHz'e yakınsa (daha az jitter) daha yüksek */
static uint32_t pll_score(const rcc_pll_t *c)
{
    return ((c->usb_hz == USB_HZ) ? 1000u : 0u) + c->vco_in_hz / 10000u;
}

bm_status_t rcc_pll_find(uint32_t in_hz, uint32_t sysclk_hz, rcc_pll_t *out)
{
    static const uint32_t p_list[4] = { 2u, 4u, 6u, 8u };
    rcc_pll_t best = { 0 };
    bool found = false;

    BM_CHECK(out != 0 && in_hz != 0u, BM_EINVAL);
    BM_CHECK(sysclk_hz != 0u && sysclk_hz <= SYSCLK_MAX, BM_EINVAL);

    for (uint32_t m = 2u; m <= 63u; m++) {
        if (in_hz % m != 0u) {
            continue;                               /* tam bölünmeyen giriş: frekans kayar */
        }
        uint32_t vin = in_hz / m;
        if (vin < VCO_IN_MIN || vin > VCO_IN_MAX) {
            continue;
        }
        for (uint32_t i = 0; i < 4u; i++) {
            uint32_t p = p_list[i];
            uint32_t vco = sysclk_hz * p;   /* SYSCLK × P = VCO; en çok 168 M × 8, 32 bit'e sığar */
            if (vco < VCO_MIN || vco > VCO_MAX || vco % vin != 0u) {
                continue;
            }
            uint32_t n = vco / vin;
            if (n < 50u || n > 432u) {
                continue;
            }
            /* Q: 48 MHz'i aşmayan en yakın değer */
            uint32_t q = (vco + USB_HZ - 1u) / USB_HZ;
            if (q < 2u)  { q = 2u; }
            if (q > 15u) { q = 15u; }

            rcc_pll_t c = {
                .m = m, .n = n, .p = p, .q = q,
                .vco_in_hz = vin, .vco_hz = vco,
                .sysclk_hz = sysclk_hz, .usb_hz = vco / q,
            };
            if (!found || pll_score(&c) > pll_score(&best)) {
                best = c;
                found = true;
            }
        }
    }
    BM_CHECK(found, BM_EINVAL);
    *out = best;
    return BM_OK;
}

/* ------------------------------------------------------------------ */
/* Çevre birimi saati                                                  */
/* ------------------------------------------------------------------ */
rcc_bus_t rcc_periph_bus(rcc_periph_t periph)
{
    return (rcc_bus_t)((uint32_t)periph / 32u);     /* RCC_PERIPH(bus, bit) = bus × 32 + bit */
}

uint32_t rcc_periph_clock(rcc_periph_t periph, const rcc_clocks_t *clk)
{
    switch (rcc_periph_bus(periph)) {
    case RCC_BUS_AHB1:
    case RCC_BUS_AHB2: return clk->hclk;
    case RCC_BUS_APB1: return clk->pclk1;
    case RCC_BUS_APB2: return clk->pclk2;
    }
    return 0u;
}

uint32_t rcc_timer_clock(uint32_t pclk_hz, uint32_t apb_div)
{
    return (apb_div == 1u) ? pclk_hz : 2u * pclk_hz;
}

uint32_t rcc_timer_clock_from_regs(uint32_t cfgr, uint32_t pllcfgr, rcc_bus_t bus)
{
    rcc_clocks_t clk;
    rcc_clocks_from_regs(cfgr, pllcfgr, &clk);      /* kitabın sürücüsü (rcc_calc.c) */

    if (bus == RCC_BUS_APB1) {
        uint32_t ppre1 = bm_field_get(cfgr, RCC_CFGR_PPRE1_Msk, RCC_CFGR_PPRE1_Pos);
        return (ppre1 & 0x4u) ? 2u * clk.pclk1 : clk.pclk1;   /* 0xx: /1 */
    }
    if (bus == RCC_BUS_APB2) {
        uint32_t ppre2 = bm_field_get(cfgr, RCC_CFGR_PPRE2_Msk, RCC_CFGR_PPRE2_Pos);
        return (ppre2 & 0x4u) ? 2u * clk.pclk2 : clk.pclk2;
    }
    return 0u;                                      /* AHB'de zamanlayıcı yok */
}

/* ------------------------------------------------------------------ */
/* Reset sebebi                                                        */
/* ------------------------------------------------------------------ */

/*
 * Birden çok bayrak birlikte gelir: açılışta POR + BOR + PIN, yazılım
 * resetinde SFT + PIN (iç reset NRST pinini de çeker). Bu yüzden en
 * belirleyiciden en genele doğru bakılır; PIN en sonda.
 */
rcc_reset_t rcc_reset_cause(uint32_t csr)
{
    if (csr & RCC_CSR_LPWRRSTF) { return RCC_RESET_LOW_POWER; }
    if (csr & RCC_CSR_WWDGRSTF) { return RCC_RESET_WWDG; }
    if (csr & RCC_CSR_IWDGRSTF) { return RCC_RESET_IWDG; }
    if (csr & RCC_CSR_SFTRSTF)  { return RCC_RESET_SOFTWARE; }
    if (csr & RCC_CSR_PORRSTF)  { return RCC_RESET_POWER_ON; }
    if (csr & RCC_CSR_BORRSTF)  { return RCC_RESET_BROWN_OUT; }
    if (csr & RCC_CSR_PINRSTF)  { return RCC_RESET_PIN; }
    return RCC_RESET_UNKNOWN;
}

const char *rcc_reset_name(rcc_reset_t cause)
{
    static const char *const name[] = {
        "UNKNOWN", "POR", "BOR", "PIN", "SOFTWARE", "IWDG", "WWDG", "LOWPOWER"
    };
    return ((uint32_t)cause < sizeof name / sizeof name[0]) ? name[cause] : "?";
}
