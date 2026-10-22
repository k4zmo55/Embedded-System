/*
 * stm32f407xx.h — Kitabın kendi aygıt başlığı (Bölüm 8'de başlar, her çevre birimi
 * bölümünde büyür).
 *
 * Kaynak: RM0090 Rev 22
 *   - Taban adresleri: Tablo 1 "STM32F4xx register boundary addresses" (s. 64-65)
 *   - RCC: Bölüm 7.3, Tablo 35 "RCC register map and reset values" (s. 266)
 *   - GPIO: Bölüm 8.4, Tablo 40 "GPIO register map and reset values" (s. 289)
 *   - FLASH_ACR: Bölüm 3.9.1 (s. 98)
 *
 * Kurallar:
 *   - Her çevre birimi bir struct; alanlar RM0090'daki sırayla, ofsetler _Static_assert ile
 *     doğrulanır. Boşluklar RESERVEDn alanlarıyla doldurulur.
 *   - Register alanları <ÇEVRE>_<REGISTER>_<ALAN>_Pos / _Msk adlarıyla (CMSIS ile aynı düzen).
 *   - Sadece kitapta kullanılan bitler tanımlıdır; yeni bölümler ekler.
 */
#ifndef STM32F407XX_H
#define STM32F407XX_H

#include <stdint.h>
#include <stddef.h>

/* Erişim niteleyicileri (CMSIS ile aynı adlar; CMSIS başlığıyla birlikte kullanılırsa çakışmasın) */
#ifndef __IO
#define __I   volatile const      /* salt okunur */
#define __O   volatile            /* salt yazılır */
#define __IO  volatile            /* okunur/yazılır */
#endif

/* ------------------------------------------------------------------ */
/* Bellek haritası (RM0090 Tablo 1)                                   */
/* ------------------------------------------------------------------ */
#define FLASH_BASE        0x08000000u
#define SRAM1_BASE        0x20000000u
#define PERIPH_BASE       0x40000000u

#define APB1PERIPH_BASE   (PERIPH_BASE + 0x00000000u)
#define APB2PERIPH_BASE   (PERIPH_BASE + 0x00010000u)
#define AHB1PERIPH_BASE   (PERIPH_BASE + 0x00020000u)

#define GPIOA_BASE        (AHB1PERIPH_BASE + 0x0000u)
#define GPIOB_BASE        (AHB1PERIPH_BASE + 0x0400u)
#define GPIOC_BASE        (AHB1PERIPH_BASE + 0x0800u)
#define GPIOD_BASE        (AHB1PERIPH_BASE + 0x0C00u)
#define GPIOE_BASE        (AHB1PERIPH_BASE + 0x1000u)
#define GPIOF_BASE        (AHB1PERIPH_BASE + 0x1400u)
#define GPIOG_BASE        (AHB1PERIPH_BASE + 0x1800u)
#define GPIOH_BASE        (AHB1PERIPH_BASE + 0x1C00u)
#define GPIOI_BASE        (AHB1PERIPH_BASE + 0x2000u)
#define RCC_BASE          (AHB1PERIPH_BASE + 0x3800u)

/* ------------------------------------------------------------------ */
/* GPIO (RM0090 8.4)                                                   */
/* ------------------------------------------------------------------ */
typedef struct {
    __IO uint32_t MODER;      /* 0x00 mod: giriş/çıkış/AF/analog       */
    __IO uint32_t OTYPER;     /* 0x04 çıkış tipi: push-pull/open-drain */
    __IO uint32_t OSPEEDR;    /* 0x08 çıkış hızı                       */
    __IO uint32_t PUPDR;      /* 0x0C pull-up/pull-down                */
    __I  uint32_t IDR;        /* 0x10 giriş verisi (salt okunur)       */
    __IO uint32_t ODR;        /* 0x14 çıkış verisi                     */
    __O  uint32_t BSRR;       /* 0x18 bit kur/temizle (salt yazılır)   */
    __IO uint32_t LCKR;       /* 0x1C yapılandırma kilidi              */
    __IO uint32_t AFR[2];     /* 0x20 AFRL, 0x24 AFRH                  */
} GPIO_TypeDef;

_Static_assert(offsetof(GPIO_TypeDef, MODER)   == 0x00u, "GPIO MODER");
_Static_assert(offsetof(GPIO_TypeDef, OTYPER)  == 0x04u, "GPIO OTYPER");
_Static_assert(offsetof(GPIO_TypeDef, OSPEEDR) == 0x08u, "GPIO OSPEEDR");
_Static_assert(offsetof(GPIO_TypeDef, PUPDR)   == 0x0Cu, "GPIO PUPDR");
_Static_assert(offsetof(GPIO_TypeDef, IDR)     == 0x10u, "GPIO IDR");
_Static_assert(offsetof(GPIO_TypeDef, ODR)     == 0x14u, "GPIO ODR");
_Static_assert(offsetof(GPIO_TypeDef, BSRR)    == 0x18u, "GPIO BSRR");
_Static_assert(offsetof(GPIO_TypeDef, LCKR)    == 0x1Cu, "GPIO LCKR");
_Static_assert(offsetof(GPIO_TypeDef, AFR)     == 0x20u, "GPIO AFR");
_Static_assert(sizeof(GPIO_TypeDef)            == 0x28u, "GPIO boyut");

#define GPIOA   ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB   ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC   ((GPIO_TypeDef *)GPIOC_BASE)
#define GPIOD   ((GPIO_TypeDef *)GPIOD_BASE)
#define GPIOE   ((GPIO_TypeDef *)GPIOE_BASE)
#define GPIOF   ((GPIO_TypeDef *)GPIOF_BASE)
#define GPIOG   ((GPIO_TypeDef *)GPIOG_BASE)
#define GPIOH   ((GPIO_TypeDef *)GPIOH_BASE)
#define GPIOI   ((GPIO_TypeDef *)GPIOI_BASE)

/* MODER: pin başına 2 bit */
#define GPIO_MODER_INPUT      0u
#define GPIO_MODER_OUTPUT     1u
#define GPIO_MODER_AF         2u
#define GPIO_MODER_ANALOG     3u
#define GPIO_MODER_Pos(pin)   (2u * (pin))
#define GPIO_MODER_Msk(pin)   (3u << GPIO_MODER_Pos(pin))

/* BSRR: alt 16 bit kur, üst 16 bit temizle */
#define GPIO_BSRR_BS(pin)     (1u << (pin))
#define GPIO_BSRR_BR(pin)     (1u << ((pin) + 16u))

/* ------------------------------------------------------------------ */
/* RCC (RM0090 7.3, STM32F405/407)                                     */
/* ------------------------------------------------------------------ */
typedef struct {
    __IO uint32_t CR;          /* 0x00 saat kontrol                   */
    __IO uint32_t PLLCFGR;     /* 0x04 PLL yapılandırma               */
    __IO uint32_t CFGR;        /* 0x08 saat yapılandırma              */
    __IO uint32_t CIR;         /* 0x0C saat kesmeleri                 */
    __IO uint32_t AHB1RSTR;    /* 0x10                                */
    __IO uint32_t AHB2RSTR;    /* 0x14                                */
    __IO uint32_t AHB3RSTR;    /* 0x18                                */
         uint32_t RESERVED0;   /* 0x1C ayrılmış                       */
    __IO uint32_t APB1RSTR;    /* 0x20                                */
    __IO uint32_t APB2RSTR;    /* 0x24                                */
         uint32_t RESERVED1[2];/* 0x28-0x2C ayrılmış                  */
    __IO uint32_t AHB1ENR;     /* 0x30 AHB1 saat açma (GPIO, DMA...)  */
    __IO uint32_t AHB2ENR;     /* 0x34                                */
    __IO uint32_t AHB3ENR;     /* 0x38                                */
         uint32_t RESERVED2;   /* 0x3C                                */
    __IO uint32_t APB1ENR;     /* 0x40 APB1 saat açma (USART2, I2C...)*/
    __IO uint32_t APB2ENR;     /* 0x44 APB2 saat açma (USART1, SPI1...)*/
         uint32_t RESERVED3[2];/* 0x48-0x4C                           */
    __IO uint32_t AHB1LPENR;   /* 0x50 uyku modunda saat              */
    __IO uint32_t AHB2LPENR;   /* 0x54                                */
    __IO uint32_t AHB3LPENR;   /* 0x58                                */
         uint32_t RESERVED4;   /* 0x5C                                */
    __IO uint32_t APB1LPENR;   /* 0x60                                */
    __IO uint32_t APB2LPENR;   /* 0x64                                */
         uint32_t RESERVED5[2];/* 0x68-0x6C                           */
    __IO uint32_t BDCR;        /* 0x70 yedek alan kontrol             */
    __IO uint32_t CSR;         /* 0x74 saat kontrol ve durum (reset sebebi) */
         uint32_t RESERVED6[2];/* 0x78-0x7C                           */
    __IO uint32_t SSCGR;       /* 0x80 yayılı spektrum                */
    __IO uint32_t PLLI2SCFGR;  /* 0x84 PLLI2S                         */
} RCC_TypeDef;

_Static_assert(offsetof(RCC_TypeDef, AHB1RSTR)   == 0x10u, "RCC AHB1RSTR");
_Static_assert(offsetof(RCC_TypeDef, APB1RSTR)   == 0x20u, "RCC APB1RSTR");
_Static_assert(offsetof(RCC_TypeDef, AHB1ENR)    == 0x30u, "RCC AHB1ENR");
_Static_assert(offsetof(RCC_TypeDef, APB1ENR)    == 0x40u, "RCC APB1ENR");
_Static_assert(offsetof(RCC_TypeDef, APB2ENR)    == 0x44u, "RCC APB2ENR");
_Static_assert(offsetof(RCC_TypeDef, AHB1LPENR)  == 0x50u, "RCC AHB1LPENR");
_Static_assert(offsetof(RCC_TypeDef, APB1LPENR)  == 0x60u, "RCC APB1LPENR");
_Static_assert(offsetof(RCC_TypeDef, BDCR)       == 0x70u, "RCC BDCR");
_Static_assert(offsetof(RCC_TypeDef, CSR)        == 0x74u, "RCC CSR");
_Static_assert(offsetof(RCC_TypeDef, SSCGR)      == 0x80u, "RCC SSCGR");
_Static_assert(offsetof(RCC_TypeDef, PLLI2SCFGR) == 0x84u, "RCC PLLI2SCFGR");

#define RCC     ((RCC_TypeDef *)RCC_BASE)

/* RCC_AHB1ENR: GPIO saatleri (bit 0..8 = GPIOA..GPIOI) */
#define RCC_AHB1ENR_GPIOAEN_Pos   0u
#define RCC_AHB1ENR_GPIOAEN_Msk   (1u << RCC_AHB1ENR_GPIOAEN_Pos)
#define RCC_AHB1ENR_GPIOCEN_Pos   2u
#define RCC_AHB1ENR_GPIOCEN_Msk   (1u << RCC_AHB1ENR_GPIOCEN_Pos)
#define RCC_AHB1ENR_GPIODEN_Pos   3u
#define RCC_AHB1ENR_GPIODEN_Msk   (1u << RCC_AHB1ENR_GPIODEN_Pos)

/* RCC_CR (RM0090 7.3.1) — Bölüm 14 */
#define RCC_CR_HSION_Msk          (1u << 0)
#define RCC_CR_HSIRDY_Msk         (1u << 1)
#define RCC_CR_HSEON_Msk          (1u << 16)
#define RCC_CR_HSERDY_Msk         (1u << 17)
#define RCC_CR_HSEBYP_Msk         (1u << 18)
#define RCC_CR_CSSON_Msk          (1u << 19)
#define RCC_CR_PLLON_Msk          (1u << 24)
#define RCC_CR_PLLRDY_Msk         (1u << 25)

/* RCC_PLLCFGR (RM0090 7.3.2) */
#define RCC_PLLCFGR_PLLM_Pos      0u        /* 6 bit, 2..63   */
#define RCC_PLLCFGR_PLLM_Msk      (0x3Fu << RCC_PLLCFGR_PLLM_Pos)
#define RCC_PLLCFGR_PLLN_Pos      6u        /* 9 bit, 50..432 */
#define RCC_PLLCFGR_PLLN_Msk      (0x1FFu << RCC_PLLCFGR_PLLN_Pos)
#define RCC_PLLCFGR_PLLP_Pos      16u       /* 2 bit: 00=/2, 01=/4, 10=/6, 11=/8 */
#define RCC_PLLCFGR_PLLP_Msk      (0x3u << RCC_PLLCFGR_PLLP_Pos)
#define RCC_PLLCFGR_PLLSRC_Msk    (1u << 22) /* 0: HSI, 1: HSE */
#define RCC_PLLCFGR_PLLQ_Pos      24u       /* 4 bit, 2..15   */
#define RCC_PLLCFGR_PLLQ_Msk      (0xFu << RCC_PLLCFGR_PLLQ_Pos)

/* RCC_CFGR (RM0090 7.3.3) */
#define RCC_CFGR_SW_Pos           0u        /* 00: HSI, 01: HSE, 10: PLL */
#define RCC_CFGR_SW_Msk           (0x3u << RCC_CFGR_SW_Pos)
#define RCC_CFGR_SWS_Pos          2u        /* SW ile aynı kodlar, durum */
#define RCC_CFGR_SWS_Msk          (0x3u << RCC_CFGR_SWS_Pos)
#define RCC_CFGR_SW_HSI           0u
#define RCC_CFGR_SW_HSE           1u
#define RCC_CFGR_SW_PLL           2u
#define RCC_CFGR_HPRE_Pos         4u        /* 0xxx: /1, 1000: /2 ... 1111: /512 */
#define RCC_CFGR_HPRE_Msk         (0xFu << RCC_CFGR_HPRE_Pos)
#define RCC_CFGR_PPRE1_Pos        10u       /* 0xx: /1, 100: /2, 101: /4, 110: /8, 111: /16 */
#define RCC_CFGR_PPRE1_Msk        (0x7u << RCC_CFGR_PPRE1_Pos)
#define RCC_CFGR_PPRE2_Pos        13u
#define RCC_CFGR_PPRE2_Msk        (0x7u << RCC_CFGR_PPRE2_Pos)
#define RCC_CFGR_MCO1_Pos         21u       /* 00: HSI, 01: LSE, 10: HSE, 11: PLL — Bölüm 15 */
#define RCC_CFGR_MCO1_Msk         (0x3u << RCC_CFGR_MCO1_Pos)
#define RCC_CFGR_MCO1PRE_Pos      24u       /* 0xx: /1, 100: /2 ... 111: /5 */
#define RCC_CFGR_MCO1PRE_Msk      (0x7u << RCC_CFGR_MCO1PRE_Pos)
#define RCC_CFGR_MCO2PRE_Pos      27u       /* 0xx: /1, 100: /2 ... 111: /5 */
#define RCC_CFGR_MCO2PRE_Msk      (0x7u << RCC_CFGR_MCO2PRE_Pos)
#define RCC_CFGR_MCO2_Pos         30u       /* 00: SYSCLK, 01: PLLI2S, 10: HSE, 11: PLL */
#define RCC_CFGR_MCO2_Msk         (0x3u << RCC_CFGR_MCO2_Pos)

/* ------------------------------------------------------------------ */
/* FLASH arayüzü (RM0090 3.9) — Bölüm 14                               */
/* ------------------------------------------------------------------ */
#define FLASH_R_BASE      (AHB1PERIPH_BASE + 0x3C00u)

typedef struct {
    __IO uint32_t ACR;         /* 0x00 erişim kontrol: bekleme, önbellek */
    __IO uint32_t KEYR;        /* 0x04                                */
    __IO uint32_t OPTKEYR;     /* 0x08                                */
    __IO uint32_t SR;          /* 0x0C                                */
    __IO uint32_t CR;          /* 0x10                                */
    __IO uint32_t OPTCR;       /* 0x14                                */
} FLASH_TypeDef;

_Static_assert(offsetof(FLASH_TypeDef, OPTCR) == 0x14u, "FLASH OPTCR");

#define FLASH   ((FLASH_TypeDef *)FLASH_R_BASE)

#define FLASH_ACR_LATENCY_Pos     0u        /* bekleme durumu sayısı, 0..7 */
#define FLASH_ACR_LATENCY_Msk     (0x7u << FLASH_ACR_LATENCY_Pos)
#define FLASH_ACR_PRFTEN_Msk      (1u << 8) /* önden okuma */
#define FLASH_ACR_ICEN_Msk        (1u << 9) /* komut önbelleği */
#define FLASH_ACR_DCEN_Msk        (1u << 10)/* veri önbelleği */

#endif /* STM32F407XX_H */
