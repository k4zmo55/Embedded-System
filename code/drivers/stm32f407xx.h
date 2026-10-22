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

/* ------------------------------------------------------------------ */
/* SYSCFG (RM0090 9.2) ve EXTI (RM0090 12.3) — Bölüm 17                */
/* ------------------------------------------------------------------ */
#define SYSCFG_BASE       (APB2PERIPH_BASE + 0x3800u)
#define EXTI_BASE         (APB2PERIPH_BASE + 0x3C00u)

typedef struct {
    __IO uint32_t MEMRMP;      /* 0x00 bellek eşleme                   */
    __IO uint32_t PMC;         /* 0x04                                 */
    __IO uint32_t EXTICR[4];   /* 0x08 hat başına 4 bit port seçimi    */
         uint32_t RESERVED[2]; /* 0x18                                 */
    __IO uint32_t CMPCR;       /* 0x20                                 */
} SYSCFG_TypeDef;

_Static_assert(offsetof(SYSCFG_TypeDef, EXTICR) == 0x08u, "SYSCFG EXTICR");
_Static_assert(offsetof(SYSCFG_TypeDef, CMPCR)  == 0x20u, "SYSCFG CMPCR");

typedef struct {
    __IO uint32_t IMR;         /* 0x00 kesme maskesi (1: açık)          */
    __IO uint32_t EMR;         /* 0x04 olay maskesi                     */
    __IO uint32_t RTSR;        /* 0x08 yükselen kenar                   */
    __IO uint32_t FTSR;        /* 0x0C düşen kenar                      */
    __IO uint32_t SWIER;       /* 0x10 yazılımla tetikleme              */
    __IO uint32_t PR;          /* 0x14 bekleyen istek (1 yazarak temizlenir) */
} EXTI_TypeDef;

_Static_assert(offsetof(EXTI_TypeDef, PR) == 0x14u, "EXTI PR");

#define SYSCFG  ((SYSCFG_TypeDef *)SYSCFG_BASE)
#define EXTI    ((EXTI_TypeDef *)EXTI_BASE)

/* IRQ_BEGIN */
/* ------------------------------------------------------------------ */
/* IRQ numaraları (PM0214 Table 17, RM0090 Table 62) — Bölüm 16       */
/* tools/gen_irqn.py ile startup.c'deki vektör tablosundan üretilir.   */
/* ------------------------------------------------------------------ */
typedef enum {
    /* Cortex-M istisnaları: negatif */
    NonMaskableInt_IRQn           = -14,
    HardFault_IRQn                = -13,
    MemoryManagement_IRQn         = -12,
    BusFault_IRQn                 = -11,
    UsageFault_IRQn               = -10,
    SVCall_IRQn                   = -5,
    DebugMonitor_IRQn             = -4,
    PendSV_IRQn                   = -2,
    SysTick_IRQn                  = -1,
    /* STM32F407 çevre birimi kesmeleri */
    WWDG_IRQn                     = 0,
    PVD_IRQn                      = 1,
    TAMP_STAMP_IRQn               = 2,
    RTC_WKUP_IRQn                 = 3,
    FLASH_IRQn                    = 4,
    RCC_IRQn                      = 5,
    EXTI0_IRQn                    = 6,
    EXTI1_IRQn                    = 7,
    EXTI2_IRQn                    = 8,
    EXTI3_IRQn                    = 9,
    EXTI4_IRQn                    = 10,
    DMA1_Stream0_IRQn             = 11,
    DMA1_Stream1_IRQn             = 12,
    DMA1_Stream2_IRQn             = 13,
    DMA1_Stream3_IRQn             = 14,
    DMA1_Stream4_IRQn             = 15,
    DMA1_Stream5_IRQn             = 16,
    DMA1_Stream6_IRQn             = 17,
    ADC_IRQn                      = 18,
    CAN1_TX_IRQn                  = 19,
    CAN1_RX0_IRQn                 = 20,
    CAN1_RX1_IRQn                 = 21,
    CAN1_SCE_IRQn                 = 22,
    EXTI9_5_IRQn                  = 23,
    TIM1_BRK_TIM9_IRQn            = 24,
    TIM1_UP_TIM10_IRQn            = 25,
    TIM1_TRG_COM_TIM11_IRQn       = 26,
    TIM1_CC_IRQn                  = 27,
    TIM2_IRQn                     = 28,
    TIM3_IRQn                     = 29,
    TIM4_IRQn                     = 30,
    I2C1_EV_IRQn                  = 31,
    I2C1_ER_IRQn                  = 32,
    I2C2_EV_IRQn                  = 33,
    I2C2_ER_IRQn                  = 34,
    SPI1_IRQn                     = 35,
    SPI2_IRQn                     = 36,
    USART1_IRQn                   = 37,
    USART2_IRQn                   = 38,
    USART3_IRQn                   = 39,
    EXTI15_10_IRQn                = 40,
    RTC_Alarm_IRQn                = 41,
    OTG_FS_WKUP_IRQn              = 42,
    TIM8_BRK_TIM12_IRQn           = 43,
    TIM8_UP_TIM13_IRQn            = 44,
    TIM8_TRG_COM_TIM14_IRQn       = 45,
    TIM8_CC_IRQn                  = 46,
    DMA1_Stream7_IRQn             = 47,
    FSMC_IRQn                     = 48,
    SDIO_IRQn                     = 49,
    TIM5_IRQn                     = 50,
    SPI3_IRQn                     = 51,
    UART4_IRQn                    = 52,
    UART5_IRQn                    = 53,
    TIM6_DAC_IRQn                 = 54,
    TIM7_IRQn                     = 55,
    DMA2_Stream0_IRQn             = 56,
    DMA2_Stream1_IRQn             = 57,
    DMA2_Stream2_IRQn             = 58,
    DMA2_Stream3_IRQn             = 59,
    DMA2_Stream4_IRQn             = 60,
    ETH_IRQn                      = 61,
    ETH_WKUP_IRQn                 = 62,
    CAN2_TX_IRQn                  = 63,
    CAN2_RX0_IRQn                 = 64,
    CAN2_RX1_IRQn                 = 65,
    CAN2_SCE_IRQn                 = 66,
    OTG_FS_IRQn                   = 67,
    DMA2_Stream5_IRQn             = 68,
    DMA2_Stream6_IRQn             = 69,
    DMA2_Stream7_IRQn             = 70,
    USART6_IRQn                   = 71,
    I2C3_EV_IRQn                  = 72,
    I2C3_ER_IRQn                  = 73,
    OTG_HS_EP1_OUT_IRQn           = 74,
    OTG_HS_EP1_IN_IRQn            = 75,
    OTG_HS_WKUP_IRQn              = 76,
    OTG_HS_IRQn                   = 77,
    DCMI_IRQn                     = 78,
    CRYP_IRQn                     = 79,
    HASH_RNG_IRQn                 = 80,
    FPU_IRQn                      = 81
} IRQn_t;
/* IRQ_END */

/* ------------------------------------------------------------------ */
/* Cortex-M4 çekirdek birimleri: NVIC ve SCB (PM0214 4.3, 4.4) — Bölüm 16 */
/* ------------------------------------------------------------------ */
#define NVIC_BASE         0xE000E100u
#define SCB_BASE          0xE000ED00u
#define NVIC_PRIO_BITS    4u        /* STM32F4: öncelik alanının sadece bit 7:4'ü var */

typedef struct {
    __IO uint32_t ISER[8];     /* 0x000 kesmeyi aç (1 yaz)             */
         uint32_t RESERVED0[24];
    __IO uint32_t ICER[8];     /* 0x080 kesmeyi kapat (1 yaz)          */
         uint32_t RESERVED1[24];
    __IO uint32_t ISPR[8];     /* 0x100 bekliyor yap (1 yaz)           */
         uint32_t RESERVED2[24];
    __IO uint32_t ICPR[8];     /* 0x180 bekleyeni temizle (1 yaz)      */
         uint32_t RESERVED3[24];
    __I  uint32_t IABR[8];     /* 0x200 aktif mi? (salt okunur)        */
         uint32_t RESERVED4[56];
    __IO uint8_t  IP[240];     /* 0x300 IRQ başına 1 byte öncelik      */
         uint32_t RESERVED5[644];
    __O  uint32_t STIR;        /* 0xE00 yazılımla kesme tetikle        */
} NVIC_TypeDef;

_Static_assert(offsetof(NVIC_TypeDef, ICER) == 0x080u, "NVIC ICER");
_Static_assert(offsetof(NVIC_TypeDef, IABR) == 0x200u, "NVIC IABR");
_Static_assert(offsetof(NVIC_TypeDef, IP)   == 0x300u, "NVIC IP");
_Static_assert(offsetof(NVIC_TypeDef, STIR) == 0xE00u, "NVIC STIR");

typedef struct {
    __I  uint32_t CPUID;       /* 0x00 çekirdek kimliği                */
    __IO uint32_t ICSR;        /* 0x04 kesme kontrol ve durum          */
    __IO uint32_t VTOR;        /* 0x08 vektör tablosu adresi (13.4)    */
    __IO uint32_t AIRCR;       /* 0x0C PRIGROUP, sistem reset          */
    __IO uint32_t SCR;         /* 0x10 uyku ayarları                   */
    __IO uint32_t CCR;         /* 0x14 yapılandırma                    */
    __IO uint8_t  SHP[12];     /* 0x18 sistem istisnalarının öncelikleri (4..15) */
    __IO uint32_t SHCSR;       /* 0x24 sistem istisnası aç/durum       */
    __IO uint32_t CFSR;        /* 0x28 fault durumu (Bölüm 29)         */
    __IO uint32_t HFSR;        /* 0x2C                                 */
    __IO uint32_t DFSR;        /* 0x30                                 */
    __IO uint32_t MMFAR;       /* 0x34                                 */
    __IO uint32_t BFAR;        /* 0x38                                 */
    __IO uint32_t AFSR;        /* 0x3C                                 */
         uint32_t RESERVED0[18];
    __IO uint32_t CPACR;       /* 0x88 FPU erişimi (11.9)              */
} SCB_TypeDef;

_Static_assert(offsetof(SCB_TypeDef, SHP)   == 0x18u, "SCB SHP");
_Static_assert(offsetof(SCB_TypeDef, CFSR)  == 0x28u, "SCB CFSR");
_Static_assert(offsetof(SCB_TypeDef, CPACR) == 0x88u, "SCB CPACR");

#define NVIC    ((NVIC_TypeDef *)NVIC_BASE)
#define SCB     ((SCB_TypeDef *)SCB_BASE)

/* SysTick (PM0214 4.5) — Bölüm 18 */
#define SYSTICK_BASE      0xE000E010u

typedef struct {
    __IO uint32_t CTRL;        /* 0x00 aç, kesme, saat kaynağı, COUNTFLAG */
    __IO uint32_t LOAD;        /* 0x04 yeniden yükleme değeri (24 bit) */
    __IO uint32_t VAL;         /* 0x08 o anki değer; yazmak sıfırlar */
    __I  uint32_t CALIB;       /* 0x0C kalibrasyon */
} SysTick_TypeDef;

#define SysTick ((SysTick_TypeDef *)SYSTICK_BASE)

#define SysTick_CTRL_ENABLE_Msk     (1u << 0)
#define SysTick_CTRL_TICKINT_Msk    (1u << 1)
#define SysTick_CTRL_CLKSOURCE_Msk  (1u << 2)   /* 1: HCLK, 0: HCLK / 8 */
#define SysTick_CTRL_COUNTFLAG_Msk  (1u << 16)
#define SysTick_LOAD_RELOAD_Msk     0x00FFFFFFu

#define SCB_AIRCR_VECTKEY         (0x05FAu << 16)   /* AIRCR'ye her yazmada gerekli anahtar */
#define SCB_AIRCR_PRIGROUP_Pos    8u
#define SCB_AIRCR_PRIGROUP_Msk    (0x7u << SCB_AIRCR_PRIGROUP_Pos)
#define SCB_ICSR_VECTACTIVE_Msk   0x1FFu            /* şu an çalışan istisnanın numarası */

#endif /* STM32F407XX_H */
