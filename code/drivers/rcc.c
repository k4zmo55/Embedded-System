/*
 * rcc.c — Saat sürücüsü (Bölüm 14, 15).
 *
 * rcc_init(&ayar) Bölüm 14'teki altı adımı herhangi bir geçerli ayar için yapar:
 *   1. Gerekiyorsa HSE'yi aç, HSERDY'yi bekle
 *   2. PLL kullanılacaksa: PLL'i kapat, RCC_PLLCFGR'yi yaz, aç, PLLRDY'yi bekle
 *   3. Hızlanıyorsak Flash bekleme durumunu ÖNCE artır
 *   4. Bus bölücüleri
 *   5. SW'yi yaz, SWS'yi bekle
 *   6. Yavaşladıysak bekleme durumunu SONRA azalt
 *
 * Hazır ayar RCC_CONFIG_168MHZ:
 *   HSE 8 MHz --/M=4--> 2 MHz --xN=168--> VCO 336 MHz --/P=2--> SYSCLK 168 MHz
 *                                                      --/Q=7--> 48 MHz (USB, SDIO, RNG)
 *   HCLK 168 MHz, PCLK1 42 MHz, PCLK2 84 MHz, Flash 5 bekleme durumu
 *
 * Derleme: rcc_calc.c ile birlikte; -I../../drivers
 */
#include "rcc.h"
#include "stm32f407xx.h"

#define TIMEOUT      100000u            /* bekleme döngüsü sınırı (HSI 16 MHz'de ~30 ms) */

const rcc_config_t RCC_CONFIG_168MHZ = {
    .sysclk   = RCC_SYSCLK_PLL,
    .pll_src  = RCC_PLLSRC_HSE,
    .pll_m    = 4u,
    .pll_n    = 168u,
    .pll_p    = 2u,
    .pll_q    = 7u,
    .ahb_div  = 1u,
    .apb1_div = 4u,
    .apb2_div = 2u,
};

/* Bir durum bitinin istenen değeri almasını bekler; süre dolarsa 0 döndürür. */
static int wait_bit(volatile uint32_t *reg, uint32_t mask, uint32_t value)
{
    for (uint32_t i = 0; i < TIMEOUT; i++) {
        if ((*reg & mask) == value) {
            return 1;
        }
    }
    return 0;
}

/* Gerçek bölen -> register kodu (RM0090 7.3.3). Değerler rcc_config_check'ten geçmiş olmalı. */
static uint32_t hpre_code(uint32_t div)
{
    uint32_t code = 0x8u;                   /* 1000: /2 */
    if (div == 1u) {
        return 0x0u;                        /* 0xxx: bölme yok */
    }
    for (uint32_t d = 2u; d < div; d *= 2u) {
        if (d != 16u) {                     /* /32 yok: 16'dan sonra 64 gelir */
            code++;
        }
    }
    return code;
}

static uint32_t ppre_code(uint32_t div)
{
    uint32_t code = 0x4u;                   /* 100: /2 */
    if (div == 1u) {
        return 0x0u;                        /* 0xx: bölme yok */
    }
    for (uint32_t d = 2u; d < div; d *= 2u) {
        code++;
    }
    return code;
}

static int need_hse(const rcc_config_t *cfg)
{
    return cfg->sysclk == RCC_SYSCLK_HSE ||
           (cfg->sysclk == RCC_SYSCLK_PLL && cfg->pll_src == RCC_PLLSRC_HSE);
}

rcc_status_t rcc_init(const rcc_config_t *cfg)
{
    rcc_clocks_t clk;
    if (rcc_config_check(cfg, &clk) != RCC_OK) {
        return RCC_ERR_CONFIG;                              /* donanıma dokunmadan reddet */
    }

    /* 1. HSE */
    if (need_hse(cfg)) {
        RCC->CR |= RCC_CR_HSEON_Msk;                        /* HSEON = 1 */
        if (!wait_bit(&RCC->CR, RCC_CR_HSERDY_Msk, RCC_CR_HSERDY_Msk)) {
            RCC->CR &= ~RCC_CR_HSEON_Msk;
            return RCC_ERR_HSE;                             /* eski saatle devam */
        }
    }

    /* 2. PLL: çalışırken ayarı değişmez; kullanılıyorsa önce HSI'a geç */
    if (cfg->sysclk == RCC_SYSCLK_PLL) {
        if (((RCC->CFGR & RCC_CFGR_SWS_Msk) >> RCC_CFGR_SWS_Pos) == RCC_CFGR_SW_PLL) {
            RCC->CFGR &= ~RCC_CFGR_SW_Msk;                  /* SW = 00: HSI */
            (void)wait_bit(&RCC->CFGR, RCC_CFGR_SWS_Msk, 0u);
        }
        RCC->CR &= ~RCC_CR_PLLON_Msk;                       /* PLLON = 0 */
        (void)wait_bit(&RCC->CR, RCC_CR_PLLRDY_Msk, 0u);

        RCC->PLLCFGR = (cfg->pll_m << RCC_PLLCFGR_PLLM_Pos)             /* PLLM */
                     | (cfg->pll_n << RCC_PLLCFGR_PLLN_Pos)             /* PLLN */
                     | (((cfg->pll_p / 2u) - 1u) << RCC_PLLCFGR_PLLP_Pos)  /* PLLP: 2->00 */
                     | ((uint32_t)cfg->pll_src << 22)                   /* PLLSRC */
                     | (cfg->pll_q << RCC_PLLCFGR_PLLQ_Pos);            /* PLLQ */

        RCC->CR |= RCC_CR_PLLON_Msk;                        /* PLLON = 1 */
        if (!wait_bit(&RCC->CR, RCC_CR_PLLRDY_Msk, RCC_CR_PLLRDY_Msk)) {
            return RCC_ERR_PLL;
        }
    }

    /* 3. Hızlanıyorsak bekleme durumunu önce artır */
    uint32_t latency = rcc_flash_latency(clk.hclk);
    uint32_t old_latency = FLASH->ACR & FLASH_ACR_LATENCY_Msk;
    if (latency > old_latency) {
        FLASH->ACR = (latency << FLASH_ACR_LATENCY_Pos)     /* LATENCY */
                   | FLASH_ACR_PRFTEN_Msk | FLASH_ACR_ICEN_Msk | FLASH_ACR_DCEN_Msk;
        if ((FLASH->ACR & FLASH_ACR_LATENCY_Msk) != latency) {
            return RCC_ERR_SWITCH;                          /* yazma etkili olmadı */
        }
    }

    /* 4. Bus bölücüleri */
    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_HPRE_Msk | RCC_CFGR_PPRE1_Msk | RCC_CFGR_PPRE2_Msk))
              | (hpre_code(cfg->ahb_div)  << RCC_CFGR_HPRE_Pos)    /* HPRE  */
              | (ppre_code(cfg->apb1_div) << RCC_CFGR_PPRE1_Pos)   /* PPRE1 */
              | (ppre_code(cfg->apb2_div) << RCC_CFGR_PPRE2_Pos);  /* PPRE2 */

    /* 5. Saat kaynağını değiştir ve bekle */
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW_Msk) | ((uint32_t)cfg->sysclk << RCC_CFGR_SW_Pos);
    if (!wait_bit(&RCC->CFGR, RCC_CFGR_SWS_Msk, (uint32_t)cfg->sysclk << RCC_CFGR_SWS_Pos)) {
        return RCC_ERR_SWITCH;
    }

    /* 6. Yavaşladıysak bekleme durumunu sonra azalt */
    if (latency < old_latency) {
        FLASH->ACR = (FLASH->ACR & ~FLASH_ACR_LATENCY_Msk) | (latency << FLASH_ACR_LATENCY_Pos);
    }
    return RCC_OK;
}

rcc_status_t rcc_init_168mhz(void)
{
    return rcc_init(&RCC_CONFIG_168MHZ);                    /* Bölüm 14'teki kısayol */
}

void rcc_get_clocks(rcc_clocks_t *clk)
{
    rcc_clocks_from_regs(RCC->CFGR, RCC->PLLCFGR, clk);
}

/* ------------------------------------------------------------------ */
/* Çevre birimi saatleri                                               */
/* ------------------------------------------------------------------ */

/* Bus numarasına göre ENR ve RSTR register'ları (RM0090 7.3.5-7.3.14) */
static volatile uint32_t *enr_reg(uint32_t bus)
{
    static volatile uint32_t *const reg[4] = {
        &RCC->AHB1ENR, &RCC->AHB2ENR, &RCC->APB1ENR, &RCC->APB2ENR
    };
    return reg[bus & 3u];
}

static volatile uint32_t *rstr_reg(uint32_t bus)
{
    static volatile uint32_t *const reg[4] = {
        &RCC->AHB1RSTR, &RCC->AHB2RSTR, &RCC->APB1RSTR, &RCC->APB2RSTR
    };
    return reg[bus & 3u];
}

void rcc_enable(rcc_periph_t periph)
{
    volatile uint32_t *reg = enr_reg((uint32_t)periph / 32u);
    *reg |= 1u << ((uint32_t)periph % 32u);                 /* xxxEN = 1 */
    (void)*reg;                                             /* errata 2.2.13: saat otursun */
}

void rcc_disable(rcc_periph_t periph)
{
    *enr_reg((uint32_t)periph / 32u) &= ~(1u << ((uint32_t)periph % 32u));   /* xxxEN = 0 */
}

void rcc_reset(rcc_periph_t periph)
{
    volatile uint32_t *reg = rstr_reg((uint32_t)periph / 32u);
    uint32_t bit = 1u << ((uint32_t)periph % 32u);
    *reg |= bit;                                            /* xxxRST = 1: reset uygula */
    *reg &= ~bit;                                           /* xxxRST = 0: bırak */
}

/* ------------------------------------------------------------------ */
/* MCO2 (Bölüm 14.8)                                                   */
/* ------------------------------------------------------------------ */
void rcc_mco2_sysclk(uint32_t div)
{
    uint32_t pre = (div <= 1u) ? 0u : (0x4u | (div - 2u));  /* 1 -> 0xx, 2..5 -> 100..111 */

    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_MCO2_Msk | RCC_CFGR_MCO2PRE_Msk))
              | (0x0u << RCC_CFGR_MCO2_Pos)                 /* MCO2 = 00: SYSCLK */
              | (pre << RCC_CFGR_MCO2PRE_Pos);              /* MCO2PRE: bölen */

    /* PC9: alternate function 0 (MCO2), en yüksek hız. GPIO ayrıntıları Bölüm 15. */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN_Msk;                /* GPIOCEN = 1 */
    (void)RCC->AHB1ENR;                                     /* errata 2.2.13: saat otursun */
    GPIOC->MODER   = (GPIOC->MODER & ~GPIO_MODER_Msk(9u))
                   | (GPIO_MODER_AF << GPIO_MODER_Pos(9u)); /* MODER9 = 10: AF */
    GPIOC->OSPEEDR |= (3u << 18);                           /* OSPEEDR9 = 11: çok yüksek */
    GPIOC->AFR[1]  &= ~(0xFu << 4);                         /* AFRH9 = 0000: AF0 */
}
