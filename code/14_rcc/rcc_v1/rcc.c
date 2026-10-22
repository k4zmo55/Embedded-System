/*
 * rcc.c — Saat sürücüsü (Bölüm 14): HSE + PLL ile 168 MHz.
 *
 * Bölüm 14'teki sürüm (dondurulmuş). Bölüm 15'te genelleştirilmiş hali: code/drivers/
 *
 *   HSE 8 MHz --/M=4--> 2 MHz --xN=168--> VCO 336 MHz --/P=2--> SYSCLK 168 MHz
 *                                                      --/Q=7--> 48 MHz (USB, SDIO, RNG)
 *   HCLK  = SYSCLK / 1 = 168 MHz   (en çok 168)
 *   PCLK1 = HCLK / 4   =  42 MHz   (en çok 42)
 *   PCLK2 = HCLK / 2   =  84 MHz   (en çok 84)
 *   Flash: 5 bekleme durumu (2,7-3,6 V, 150 < HCLK <= 168), önden okuma ve önbellekler açık
 *
 * Derleme: rcc_calc.c ile birlikte; -I../../drivers
 */
#include "rcc.h"
#include "stm32f407xx.h"

#define PLL_M        4u
#define PLL_N        168u
#define PLL_P        2u
#define PLL_Q        7u
#define TIMEOUT      100000u            /* bekleme döngüsü sınırı (HSI 16 MHz'de ~30 ms) */

/* Bir durum bitinin 1 olmasını bekler; süre dolarsa 0 döndürür. */
static int wait_set(volatile uint32_t *reg, uint32_t mask)
{
    for (uint32_t i = 0; i < TIMEOUT; i++) {
        if (*reg & mask) {
            return 1;
        }
    }
    return 0;
}

rcc_status_t rcc_init_168mhz(void)
{
    /* 1. HSE'yi aç ve kristalin oturmasını bekle */
    RCC->CR |= RCC_CR_HSEON_Msk;                            /* HSEON = 1 */
    if (!wait_set(&RCC->CR, RCC_CR_HSERDY_Msk)) {           /* HSERDY = 1 ? */
        RCC->CR &= ~RCC_CR_HSEON_Msk;
        return RCC_ERR_HSE;                                 /* HSI ile devam */
    }

    /* 2. PLL'i ayarla (PLL kapalıyken yazılmalı; reset sonrası kapalı) */
    RCC->PLLCFGR = (PLL_M << RCC_PLLCFGR_PLLM_Pos)          /* PLLM = 4   */
                 | (PLL_N << RCC_PLLCFGR_PLLN_Pos)          /* PLLN = 168 */
                 | (((PLL_P / 2u) - 1u) << RCC_PLLCFGR_PLLP_Pos)   /* PLLP = 00: /2 */
                 | RCC_PLLCFGR_PLLSRC_Msk                   /* PLLSRC = 1: HSE */
                 | (PLL_Q << RCC_PLLCFGR_PLLQ_Pos);         /* PLLQ = 7   */

    /* 3. PLL'i aç ve kilitlenmesini bekle */
    RCC->CR |= RCC_CR_PLLON_Msk;                            /* PLLON = 1 */
    if (!wait_set(&RCC->CR, RCC_CR_PLLRDY_Msk)) {           /* PLLRDY = 1 ? */
        return RCC_ERR_PLL;
    }

    /* 4. Flash'ı yeni hıza hazırla: hızlanmadan ÖNCE */
    FLASH->ACR = (5u << FLASH_ACR_LATENCY_Pos)              /* LATENCY = 5 WS */
               | FLASH_ACR_PRFTEN_Msk                       /* PRFTEN = 1 */
               | FLASH_ACR_ICEN_Msk                         /* ICEN = 1 */
               | FLASH_ACR_DCEN_Msk;                        /* DCEN = 1 */
    if ((FLASH->ACR & FLASH_ACR_LATENCY_Msk) != (5u << FLASH_ACR_LATENCY_Pos)) {
        return RCC_ERR_SWITCH;                              /* yazma etkili olmadı */
    }

    /* 5. Bus bölücüleri: AHB /1, APB1 /4, APB2 /2 */
    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_HPRE_Msk | RCC_CFGR_PPRE1_Msk | RCC_CFGR_PPRE2_Msk))
              | (0x0u << RCC_CFGR_HPRE_Pos)                 /* HPRE  = 0000: /1 */
              | (0x5u << RCC_CFGR_PPRE1_Pos)                /* PPRE1 = 101:  /4 */
              | (0x4u << RCC_CFGR_PPRE2_Pos);               /* PPRE2 = 100:  /2 */

    /* 6. Saat kaynağını PLL yap ve değişmesini bekle */
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW_Msk) | (RCC_CFGR_SW_PLL << RCC_CFGR_SW_Pos);
    for (uint32_t i = 0; i < TIMEOUT; i++) {
        if (((RCC->CFGR & RCC_CFGR_SWS_Msk) >> RCC_CFGR_SWS_Pos) == RCC_CFGR_SW_PLL) {
            return RCC_OK;                                  /* SWS = 10: PLL */
        }
    }
    return RCC_ERR_SWITCH;
}

void rcc_get_clocks(rcc_clocks_t *clk)
{
    rcc_clocks_from_regs(RCC->CFGR, RCC->PLLCFGR, clk);
}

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
