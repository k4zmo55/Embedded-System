/*
 * rcc_config_test.c — Lab 15.3 çözümü: rcc_config_check()'i host'ta test eder.
 *
 * Yapılandırma struct'ları karta yüklenmeden önce doğrulanır: hangi ayarın geçerli
 * olduğunu ve hangi sınırı aştığını kart olmadan görürüz.
 *
 *   make rcc_config_test
 *   ./rcc_config_test
 */
#include <stdio.h>
#include "rcc.h"

static int fails;

static void check(const char *name, const rcc_config_t *cfg, rcc_status_t expect)
{
    rcc_clocks_t c = { 0 };
    rcc_status_t st = rcc_config_check(cfg, &c);
    printf("%-22s %-14s", name, st == RCC_OK ? "RCC_OK" : "RCC_ERR_CONFIG");
    if (st == RCC_OK) {
        printf(" %3lu/%3lu/%2lu/%2lu MHz  %lu WS", (unsigned long)(c.sysclk / 1000000u),
               (unsigned long)(c.hclk / 1000000u), (unsigned long)(c.pclk1 / 1000000u),
               (unsigned long)(c.pclk2 / 1000000u), (unsigned long)rcc_flash_latency(c.hclk));
    }
    printf("%s\n", st == expect ? "" : "   <-- BEKLENMEYEN");
    fails += (st != expect);
}

int main(void)
{
    const rcc_config_t mhz168 = {           /* Bölüm 14'teki ayar */
        .sysclk = RCC_SYSCLK_PLL, .pll_src = RCC_PLLSRC_HSE,
        .pll_m = 4, .pll_n = 168, .pll_p = 2, .pll_q = 7,
        .ahb_div = 1, .apb1_div = 4, .apb2_div = 2,
    };
    const rcc_config_t mhz120 = {           /* Lab 14.2'de bulunan ayar */
        .sysclk = RCC_SYSCLK_PLL, .pll_src = RCC_PLLSRC_HSE,
        .pll_m = 4, .pll_n = 120, .pll_p = 2, .pll_q = 5,
        .ahb_div = 1, .apb1_div = 4, .apb2_div = 2,
    };
    const rcc_config_t hsi = {              /* reset durumu: sadece bölenler 1 */
        .sysclk = RCC_SYSCLK_HSI, .ahb_div = 1, .apb1_div = 1, .apb2_div = 1,
    };

    rcc_config_t bad_apb1 = mhz168;
    bad_apb1.apb1_div = 2;                  /* PCLK1 = 84 MHz > 42 */
    rcc_config_t slow = mhz168;
    slow.pll_m = 8;                         /* VCO girişi 1 MHz, VCO 168 -> SYSCLK 84 MHz */
    rcc_config_t bad_vco = mhz168;
    bad_vco.pll_m = 2;                      /* VCO girişi 4 MHz > 2 MHz */
    rcc_config_t bad_div = mhz168;
    bad_div.ahb_div = 3;                    /* /3 diye bir bölen yok */
    rcc_config_t empty = { 0 };             /* bölenler 0: unutulmuş alanlar */

    printf("ayar                   sonuç          SYS/HCLK/P1/P2      Flash\n");
    check("168 MHz (HSE+PLL)", &mhz168, RCC_OK);
    check("120 MHz (HSE+PLL)", &mhz120, RCC_OK);
    check("HSI 16 MHz", &hsi, RCC_OK);
    check("M=8: 84 MHz", &slow, RCC_OK);
    check("M=2: VCO 4 MHz", &bad_vco, RCC_ERR_CONFIG);
    check("APB1 /2", &bad_apb1, RCC_ERR_CONFIG);
    check("AHB /3", &bad_div, RCC_ERR_CONFIG);
    check("{ 0 } struct", &empty, RCC_ERR_CONFIG);

    printf("%s\n", fails ? "BAŞARISIZ" : "Hepsi geçti.");
    return fails != 0;
}
