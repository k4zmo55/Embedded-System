/*
 * clock_switch/main.c — Proje 2: çalışırken saat değiştir (notes/01_rcc/01_rcc.md)
 *
 * Mavi butona her basışta sıradaki saat ayarına geçilir:
 *   HSI 16 MHz -> HSE 8 MHz -> PLL 84 MHz -> PLL 168 MHz -> HSI 16 MHz ...
 * Yeşil LED sabit sayılı bir döngüyle yanıp söner: saat arttıkça hızlanır.
 * PC9'dan (MCO2) SYSCLK / 4 çıkar; osiloskopla ölçülür.
 * PLL ayarları rcc_pll_find() ile hesaplanır, elle yazılmaz.
 * rcc_init() hata verirse kırmızı LED yanar, eski saatle devam edilir.
 *
 * Derleme (notes/01_rcc/code içinde):  mingw32-make clock_switch.elf
 */
#include "board.h"
#include "rcc_helper.h"

volatile rcc_clocks_t now;                                  /* GDB: p now */

/* Hedef SYSCLK'den tam bir rcc_config_t üretir (bus sınırlarına uyan bölücülerle). */
static bm_status_t make_config(rcc_sysclk_t src, uint32_t sysclk_hz, rcc_config_t *cfg)
{
    *cfg = (rcc_config_t){ .sysclk = src, .ahb_div = 1u, .apb1_div = 1u, .apb2_div = 1u };

    if (src == RCC_SYSCLK_PLL) {
        rcc_pll_t p;
        BM_CHECK(rcc_pll_find(RCC_HSE_HZ, sysclk_hz, &p) == BM_OK, BM_EINVAL);
        cfg->pll_src = RCC_PLLSRC_HSE;
        cfg->pll_m = p.m;
        cfg->pll_n = p.n;
        cfg->pll_p = p.p;
        cfg->pll_q = p.q;
    }
    /* APB1 <= 42 MHz, APB2 <= 84 MHz: en küçük yeterli bölücü */
    while (sysclk_hz / cfg->apb1_div > 42000000u) { cfg->apb1_div *= 2u; }
    while (sysclk_hz / cfg->apb2_div > 84000000u) { cfg->apb2_div *= 2u; }
    return BM_OK;
}

static int button_pressed(void)
{
    static int last;
    int cur = gpio_read(BUTTON_USER);
    int edge = cur && !last;                                /* 0 -> 1 geçişi */
    last = cur;
    return edge;
}

int main(void)
{
    static const struct { rcc_sysclk_t src; uint32_t hz; } step[] = {
        { RCC_SYSCLK_HSI,  16000000u },
        { RCC_SYSCLK_HSE,   8000000u },
        { RCC_SYSCLK_PLL,  84000000u },
        { RCC_SYSCLK_PLL, 168000000u },
    };
    const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };
    const gpio_config_t in  = { .mode = GPIO_MODE_INPUT };
    unsigned idx = 0u;

    rcc_enable(RCC_GPIOD);
    rcc_enable(RCC_GPIOA);
    gpio_init(LED_GREEN, &out);
    gpio_init(LED_RED, &out);
    gpio_init(BUTTON_USER, &in);
    rcc_mco2_sysclk(4u);                                    /* PC9 = SYSCLK / 4 */

    for (;;) {
        rcc_get_clocks((rcc_clocks_t *)&now);
        gpio_toggle(LED_GREEN);
        for (volatile uint32_t i = 0; i < 400000u; i++) {   /* süre saate bağlı */
            if (button_pressed()) {
                rcc_config_t cfg;
                idx = (idx + 1u) % (sizeof step / sizeof step[0]);
                int ok = make_config(step[idx].src, step[idx].hz, &cfg) == BM_OK
                      && rcc_init(&cfg) == RCC_OK;
                gpio_write(LED_RED, !ok);
                break;
            }
        }
    }
}
