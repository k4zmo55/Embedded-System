/*
 * rcc_helper_test.c — RCC yardımcılarının host testleri (notes/01_rcc/01_rcc.md).
 *
 * Donanım yok: register yerine düz değişken, saat yerine sayı kullanılır.
 * Derleme ve çalıştırma (notes/01_rcc/code içinde):
 *   mingw32-make test
 */
#include <stdio.h>
#include "rcc_helper.h"

static int fails;

#define EXPECT_EQ(a, b) do {                                                     \
    unsigned long _a = (unsigned long)(a), _b = (unsigned long)(b);              \
    if (_a != _b) { printf("  HATA %s:%d  %s = %lu, beklenen %lu\n",             \
                           __FILE__, __LINE__, #a, _a, _b); fails++; }           \
} while (0)

static void show_pll(const char *name, uint32_t in, uint32_t target)
{
    rcc_pll_t p;
    bm_status_t st = rcc_pll_find(in, target, &p);
    if (st != BM_OK) {
        printf("%-12s %3lu MHz -> %3lu MHz : ayar yok\n", name,
               (unsigned long)(in / 1000000u), (unsigned long)(target / 1000000u));
        return;
    }
    printf("%-12s %3lu MHz -> %3lu MHz : M=%-2lu N=%-3lu P=%lu Q=%-2lu  VCO=%lu MHz  USB=%lu.%03lu MHz\n",
           name, (unsigned long)(in / 1000000u), (unsigned long)(target / 1000000u),
           (unsigned long)p.m, (unsigned long)p.n, (unsigned long)p.p, (unsigned long)p.q,
           (unsigned long)(p.vco_hz / 1000000u), (unsigned long)(p.usb_hz / 1000000u),
           (unsigned long)((p.usb_hz % 1000000u) / 1000u));
}

static void test_bm(void)
{
    volatile uint32_t reg = 0xFFFFFFFFu;            /* sahte register */

    EXPECT_EQ(BM_MASK(2u, 6u), 0xC0u);
    EXPECT_EQ(BM_MASK(32u, 0u), 0xFFFFFFFFu);

    bm_field_write(&reg, BM_MASK(2u, 6u), 6u, 1u);  /* MODER3 = 01 */
    EXPECT_EQ(reg, 0xFFFFFF7Fu);                    /* sadece bit 7 sıfırlandı */
    EXPECT_EQ(bm_field_get(reg, BM_MASK(2u, 6u), 6u), 1u);
    EXPECT_EQ(bm_field_fits(BM_MASK(2u, 6u), 6u, 3u), 1);
    EXPECT_EQ(bm_field_fits(BM_MASK(2u, 6u), 6u, 4u), 0);

    reg = 0u;
    EXPECT_EQ(bm_wait_set(&reg, BM_BIT(17), 10u), BM_ETIMEOUT);   /* HSERDY hiç gelmez */
    reg = BM_BIT(17);
    EXPECT_EQ(bm_wait_set(&reg, BM_BIT(17), 10u), BM_OK);
}

static void test_pll(void)
{
    rcc_pll_t p;

    EXPECT_EQ(rcc_pll_find(8000000u, 168000000u, &p), BM_OK);     /* kitaptaki ayar */
    EXPECT_EQ(p.m, 4u);
    EXPECT_EQ(p.n, 168u);
    EXPECT_EQ(p.p, 2u);
    EXPECT_EQ(p.q, 7u);
    EXPECT_EQ(p.usb_hz, 48000000u);

    EXPECT_EQ(rcc_pll_find(16000000u, 168000000u, &p), BM_OK);    /* HSI kaynaklı */
    EXPECT_EQ(p.m, 8u);
    EXPECT_EQ(p.vco_in_hz, 2000000u);

    EXPECT_EQ(rcc_pll_find(8000000u, 200000000u, &p), BM_EINVAL); /* 168 MHz üstü: PLL kurabilir, MCU kaldıramaz */
}

static void test_clocks(void)
{
    rcc_clocks_t clk = { 168000000u, 168000000u, 42000000u, 84000000u };

    EXPECT_EQ(rcc_periph_bus(RCC_GPIOD), RCC_BUS_AHB1);
    EXPECT_EQ(rcc_periph_bus(RCC_USART2), RCC_BUS_APB1);
    EXPECT_EQ(rcc_periph_bus(RCC_SPI1), RCC_BUS_APB2);
    EXPECT_EQ(rcc_periph_clock(RCC_USART2, &clk), 42000000u);
    EXPECT_EQ(rcc_periph_clock(RCC_USART1, &clk), 84000000u);
    EXPECT_EQ(rcc_periph_clock(RCC_DMA1, &clk), 168000000u);

    EXPECT_EQ(rcc_timer_clock(42000000u, 4u), 84000000u);          /* ×2 kuralı */
    EXPECT_EQ(rcc_timer_clock(16000000u, 1u), 16000000u);

    /* 168 MHz ayarının register değerleri: PPRE1 = 101 (/4), PPRE2 = 100 (/2), SWS = PLL */
    uint32_t cfgr    = (0x5u << 10) | (0x4u << 13) | (0x2u << 2) | 0x2u;
    uint32_t pllcfgr = 4u | (168u << 6) | (0u << 16) | (1u << 22) | (7u << 24);
    EXPECT_EQ(rcc_timer_clock_from_regs(cfgr, pllcfgr, RCC_BUS_APB1), 84000000u);
    EXPECT_EQ(rcc_timer_clock_from_regs(cfgr, pllcfgr, RCC_BUS_APB2), 168000000u);
    EXPECT_EQ(rcc_timer_clock_from_regs(0u, 0x24003010u, RCC_BUS_APB1), 16000000u); /* reset */
}

static void test_reset(void)
{
    EXPECT_EQ(rcc_reset_cause(0x0E000000u), RCC_RESET_POWER_ON);   /* POR+PIN+BOR */
    EXPECT_EQ(rcc_reset_cause(0x04000000u), RCC_RESET_PIN);
    EXPECT_EQ(rcc_reset_cause(0x14000000u), RCC_RESET_SOFTWARE);   /* SFT+PIN */
    EXPECT_EQ(rcc_reset_cause(0x24000000u), RCC_RESET_IWDG);       /* IWDG+PIN */
    EXPECT_EQ(rcc_reset_cause(0u), RCC_RESET_UNKNOWN);

    const uint32_t csr[] = { 0x0E000000u, 0x04000000u, 0x14000000u, 0x24000000u, 0x02000000u };
    for (unsigned i = 0; i < sizeof csr / sizeof csr[0]; i++) {
        printf("RCC_CSR = 0x%08lX  ->  %s\n", (unsigned long)csr[i],
               rcc_reset_name(rcc_reset_cause(csr[i])));
    }
}

int main(void)
{
    test_bm();
    test_pll();
    test_clocks();
    test_reset();

    puts("");
    show_pll("HSE", 8000000u, 168000000u);
    show_pll("HSE", 8000000u, 120000000u);
    show_pll("HSE", 8000000u, 84000000u);
    show_pll("HSI", 16000000u, 168000000u);
    show_pll("HSE", 8000000u, 100000000u);
    show_pll("HSE", 25000000u, 168000000u);

    printf("\n%s (%d hata)\n", fails ? "BAŞARISIZ" : "Tüm testler geçti", fails);
    return fails != 0;
}
