/*
 * clock_test.c — Lab 14.3 çözümü: rcc_clocks_from_regs()'u host'ta test eder.
 *
 * Saat hesabı register değerlerini parametre olarak aldığı için karta gerek yok:
 * RM0090'daki reset değerleri ve kendi 168 MHz ayarımızla sonuçlar kontrol edilir.
 *
 *   make clock_test
 *   ./clock_test
 */
#include <stdio.h>
#include "rcc.h"
#include "stm32f407xx.h"

static int fails;

static void check(const char *name, uint32_t cfgr, uint32_t pllcfgr,
                  uint32_t sys, uint32_t p1, uint32_t p2)
{
    rcc_clocks_t c;
    rcc_clocks_from_regs(cfgr, pllcfgr, &c);
    int ok = (c.sysclk == sys && c.hclk == sys && c.pclk1 == p1 && c.pclk2 == p2);
    printf("%-26s SYSCLK %3lu  HCLK %3lu  PCLK1 %3lu  PCLK2 %3lu MHz  %s\n", name,
           (unsigned long)(c.sysclk / 1000000u), (unsigned long)(c.hclk / 1000000u),
           (unsigned long)(c.pclk1 / 1000000u), (unsigned long)(c.pclk2 / 1000000u),
           ok ? "OK" : "HATA");
    fails += !ok;
}

int main(void)
{
    /* Reset: CFGR = 0 (HSI), PLLCFGR = 0x2400 3010 (RM0090 7.3.2) */
    check("reset (HSI)", 0x00000000u, 0x24003010u, 16000000u, 16000000u, 16000000u);

    /* Bizim ayar: M=4, N=168, P=2 (00), HSE, Q=7; SWS=PLL, PPRE1=/4, PPRE2=/2 */
    uint32_t pll  = (4u << RCC_PLLCFGR_PLLM_Pos) | (168u << RCC_PLLCFGR_PLLN_Pos)
                  | RCC_PLLCFGR_PLLSRC_Msk | (7u << RCC_PLLCFGR_PLLQ_Pos);
    uint32_t cfgr = (RCC_CFGR_SW_PLL << RCC_CFGR_SWS_Pos)
                  | (0x5u << RCC_CFGR_PPRE1_Pos) | (0x4u << RCC_CFGR_PPRE2_Pos);
    check("HSE + PLL (rcc_init)", cfgr, pll, 168000000u, 42000000u, 84000000u);

    /* Doğrudan HSE, bölücü yok */
    check("HSE", RCC_CFGR_SW_HSE << RCC_CFGR_SWS_Pos, 0x24003010u,
          8000000u, 8000000u, 8000000u);

    printf("%s\n", fails ? "BAŞARISIZ" : "Hepsi geçti.");
    return fails != 0;
}
