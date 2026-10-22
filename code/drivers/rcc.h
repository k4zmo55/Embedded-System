/*
 * rcc.h — Saat sürücüsü (Bölüm 14'te başladı, Bölüm 15'te genelleştirildi).
 *
 * İki iş yapar:
 *   1. Saat ağacını ayarlamak: rcc_init(&ayar). Ayar bir rcc_config_t struct'ıdır;
 *      bölenler gerçek değerleriyle (1, 2, 4...) yazılır, register kodlamasını sürücü yapar.
 *      Hazır ayar: RCC_CONFIG_168MHZ (HSE 8 MHz + PLL). rcc_init_168mhz() bunun kısayolu.
 *   2. Çevre birimi saatini açmak/kapatmak/resetlemek: rcc_enable(RCC_GPIOD) gibi.
 *      Her çevre birimi tek bir rcc_periph_t değeriyle tanınır: hangi bus, hangi bit.
 *
 *   rcc_config_check()      ayarı donanıma dokunmadan doğrular ve frekansları hesaplar
 *   rcc_clocks_from_regs()  register değerlerinden frekansları hesaplar
 *   (ikisi de rcc_calc.c'de; host'ta test edilebilir)
 *
 * Derleme: rcc.c ve rcc_calc.c projeye eklenir; -I../../drivers
 */
#ifndef RCC_H
#define RCC_H

#include <stdint.h>

#define RCC_HSI_HZ   16000000u      /* iç RC osilatör */
#define RCC_HSE_HZ    8000000u      /* kartta X2 kristali (UM1472 7.11) */

/* ------------------------------------------------------------------ */
/* Saat ağacı ayarı                                                    */
/* ------------------------------------------------------------------ */
typedef enum {
    RCC_SYSCLK_HSI = 0,             /* RCC_CFGR SW kodlarıyla aynı sıra */
    RCC_SYSCLK_HSE = 1,
    RCC_SYSCLK_PLL = 2
} rcc_sysclk_t;

typedef enum {
    RCC_PLLSRC_HSI = 0,
    RCC_PLLSRC_HSE = 1
} rcc_pllsrc_t;

typedef struct {
    rcc_sysclk_t sysclk;            /* sistem saatinin kaynağı */
    rcc_pllsrc_t pll_src;           /* PLL kullanılıyorsa girişi */
    uint32_t pll_m;                 /* 2..63, VCO girişi 1..2 MHz */
    uint32_t pll_n;                 /* 50..432, VCO 100..432 MHz */
    uint32_t pll_p;                 /* 2, 4, 6, 8 */
    uint32_t pll_q;                 /* 2..15, USB için VCO / Q = 48 MHz */
    uint32_t ahb_div;               /* 1, 2, 4, 8, 16, 64, 128, 256, 512 */
    uint32_t apb1_div;              /* 1, 2, 4, 8, 16 */
    uint32_t apb2_div;              /* 1, 2, 4, 8, 16 */
} rcc_config_t;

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
    RCC_ERR_SWITCH,                 /* saat kaynağı değişmedi */
    RCC_ERR_CONFIG                  /* ayar sınırların dışında */
} rcc_status_t;

extern const rcc_config_t RCC_CONFIG_168MHZ;    /* HSE + PLL: 168 / 42 / 84 MHz */

rcc_status_t rcc_init(const rcc_config_t *cfg);
rcc_status_t rcc_init_168mhz(void);
void rcc_get_clocks(rcc_clocks_t *clk);
void rcc_mco2_sysclk(uint32_t div);

/* Donanımsız hesaplar (rcc_calc.c) */
rcc_status_t rcc_config_check(const rcc_config_t *cfg, rcc_clocks_t *clk);
uint32_t rcc_flash_latency(uint32_t hclk);
void rcc_clocks_from_regs(uint32_t cfgr, uint32_t pllcfgr, rcc_clocks_t *clk);

/* ------------------------------------------------------------------ */
/* Çevre birimi saatleri                                               */
/* ------------------------------------------------------------------ */
typedef enum {
    RCC_BUS_AHB1 = 0,
    RCC_BUS_AHB2 = 1,
    RCC_BUS_APB1 = 2,
    RCC_BUS_APB2 = 3
} rcc_bus_t;

/* Kimlik = bus × 32 + bit numarası (RCC_xxxENR ve RCC_xxxRSTR'de aynı bit) */
#define RCC_PERIPH(bus, bit)   ((uint32_t)(bus) * 32u + (bit))

typedef enum {
    RCC_GPIOA  = RCC_PERIPH(RCC_BUS_AHB1, 0),
    RCC_GPIOB  = RCC_PERIPH(RCC_BUS_AHB1, 1),
    RCC_GPIOC  = RCC_PERIPH(RCC_BUS_AHB1, 2),
    RCC_GPIOD  = RCC_PERIPH(RCC_BUS_AHB1, 3),
    RCC_GPIOE  = RCC_PERIPH(RCC_BUS_AHB1, 4),
    RCC_GPIOF  = RCC_PERIPH(RCC_BUS_AHB1, 5),
    RCC_GPIOG  = RCC_PERIPH(RCC_BUS_AHB1, 6),
    RCC_GPIOH  = RCC_PERIPH(RCC_BUS_AHB1, 7),
    RCC_GPIOI  = RCC_PERIPH(RCC_BUS_AHB1, 8),
    RCC_DMA1   = RCC_PERIPH(RCC_BUS_AHB1, 21),
    RCC_DMA2   = RCC_PERIPH(RCC_BUS_AHB1, 22),
    RCC_TIM2   = RCC_PERIPH(RCC_BUS_APB1, 0),
    RCC_TIM3   = RCC_PERIPH(RCC_BUS_APB1, 1),
    RCC_TIM4   = RCC_PERIPH(RCC_BUS_APB1, 2),
    RCC_SPI2   = RCC_PERIPH(RCC_BUS_APB1, 14),
    RCC_USART2 = RCC_PERIPH(RCC_BUS_APB1, 17),
    RCC_USART3 = RCC_PERIPH(RCC_BUS_APB1, 18),
    RCC_I2C1   = RCC_PERIPH(RCC_BUS_APB1, 21),
    RCC_CAN1   = RCC_PERIPH(RCC_BUS_APB1, 25),
    RCC_PWR    = RCC_PERIPH(RCC_BUS_APB1, 28),
    RCC_TIM1   = RCC_PERIPH(RCC_BUS_APB2, 0),
    RCC_USART1 = RCC_PERIPH(RCC_BUS_APB2, 4),
    RCC_ADC1   = RCC_PERIPH(RCC_BUS_APB2, 8),
    RCC_SPI1   = RCC_PERIPH(RCC_BUS_APB2, 12),
    RCC_SYSCFG = RCC_PERIPH(RCC_BUS_APB2, 14)
} rcc_periph_t;

void rcc_enable(rcc_periph_t periph);
void rcc_disable(rcc_periph_t periph);
void rcc_reset(rcc_periph_t periph);

#endif /* RCC_H */
