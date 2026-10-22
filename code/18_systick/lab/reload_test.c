/*
 * reload_test.c — Lab 18.1 çözümü: farklı saat ve tick frekansları için RELOAD hesabı.
 *
 * systick_reload_for() donanıma dokunmadığı için host'ta çalışır. 24 bitlik sınırın
 * nerede aşıldığını ve HCLK / 8'in ne zaman işe yaradığını gösterir.
 *
 *   make reload_test
 *   ./reload_test
 */
#include <stdio.h>
#include "systick.h"

static const char *status_name(systick_status_t st)
{
    switch (st) {
    case SYSTICK_OK:          return "OK";
    case SYSTICK_ERR_PARAM:   return "ERR_PARAM";
    case SYSTICK_ERR_RANGE:   return "ERR_RANGE";
    case SYSTICK_ERR_INEXACT: return "ERR_INEXACT";
    }
    return "?";
}

static void row(uint32_t hclk, systick_clk_t clk, uint32_t hz)
{
    uint32_t reload = 0;
    systick_status_t st = systick_reload_for(hclk, clk, hz, &reload);
    printf("%8.4f MHz  %-7s %5lu Hz   ", hclk / 1e6,
           clk == SYSTICK_CLK_HCLK ? "HCLK" : "HCLK/8", (unsigned long)hz);
    if (st == SYSTICK_OK) {
        printf("RELOAD = %8lu (0x%06lX)\n", (unsigned long)reload, (unsigned long)reload);
    } else {
        printf("%s\n", status_name(st));
    }
}

int main(void)
{
    printf("    HCLK      kaynak  tick      sonuç\n");
    row(16000000u,  SYSTICK_CLK_HCLK,      1000u);  /* reset sonrası HSI */
    row(168000000u, SYSTICK_CLK_HCLK,      1000u);  /* Bölüm 14 ayarı */
    row(168000000u, SYSTICK_CLK_HCLK_DIV8, 1000u);
    row(168000000u, SYSTICK_CLK_HCLK,        10u);  /* 16,8 milyon > 2^24 */
    row(168000000u, SYSTICK_CLK_HCLK_DIV8,   10u);
    row(168000000u, SYSTICK_CLK_HCLK,         1u);
    row(168000000u, SYSTICK_CLK_HCLK,       300u);  /* 1000'i bölmüyor */
    row(14745600u,  SYSTICK_CLK_HCLK,      1000u);  /* UART kristali: 14745,6 çevrim */
    return 0;
}
