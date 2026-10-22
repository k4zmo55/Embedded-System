/*
 * startup.c — STM32F407 için tam açılış kodu (Bölüm 13).
 *
 * code/platform/: Bölüm 14'ten itibaren bütün kart projelerinin ortak dosyası.
 * Bölüm 13'teki code/13_linker_startup/common/ ile aynı.
 *
 * Bölüm 2'deki startup'a göre farklar:
 *   - Vektör tablosunda bütün çevre birimi kesmeleri var (RM0090 Table 62, 82 IRQ).
 *     Bu liste tools/gen_startup.py ile RM0090'ın metninden üretildi.
 *   - main'den önce SystemInit() çağrılır. Varsayılan sürüm FPU'yu açar;
 *     uygulama aynı adla kendi SystemInit'ini yazarsa o kullanılır (weak).
 *   - .data'nın içinde RAM'de çalışacak kod (.ramfunc) da kopyalanır (linker.ld).
 *
 * Derleme: Makefile'lar bu dosyayı diğer kaynaklarla birlikte derler.
 */
#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _sidata, _sdata, _edata;
extern uint32_t _sbss, _ebss;

int main(void);

#define SCB_CPACR   (*(volatile uint32_t *)0xE000ED88u)

/* Varsayılan sistem ayarı: FPU'yu aç (CP10, CP11 tam erişim, PM0214 4.6.1).
 * Saat ayarı yok: işlemci reset sonrası HSI (16 MHz) ile çalışır. Bölüm 14'te
 * uygulama kendi SystemInit'ini yazıp 168 MHz'e çıkacak. */
__attribute__((weak)) void SystemInit(void)
{
    SCB_CPACR |= (0xFu << 20);
    __asm__ volatile("dsb\n\tisb");
}

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata) {             /* 1. .data (ve .ramfunc): Flash -> RAM */
        *dst++ = *src++;
    }
    for (dst = &_sbss; dst < &_ebss; dst++) {   /* 2. .bss = 0 */
        *dst = 0;
    }
    SystemInit();                       /* 3. sistem ayarları */
    main();                             /* 4. uygulama */
    for (;;) {
    }
}

void Default_Handler(void)
{
    for (;;) {                          /* beklenmeyen kesme: burada dur, GDB ile bak */
    }
}

/* Cortex-M istisnaları */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));

/* STM32F407 çevre birimi kesmeleri (RM0090 Table 62) */
void WWDG_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler              (void) __attribute__((weak, alias("Default_Handler")));
void TAMP_STAMP_IRQHandler       (void) __attribute__((weak, alias("Default_Handler")));
void RTC_WKUP_IRQHandler         (void) __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler            (void) __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler              (void) __attribute__((weak, alias("Default_Handler")));
void EXTI0_IRQHandler            (void) __attribute__((weak, alias("Default_Handler")));
void EXTI1_IRQHandler            (void) __attribute__((weak, alias("Default_Handler")));
void EXTI2_IRQHandler            (void) __attribute__((weak, alias("Default_Handler")));
void EXTI3_IRQHandler            (void) __attribute__((weak, alias("Default_Handler")));
void EXTI4_IRQHandler            (void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream0_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream1_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream2_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream3_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream4_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream5_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream6_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void ADC_IRQHandler              (void) __attribute__((weak, alias("Default_Handler")));
void CAN1_TX_IRQHandler          (void) __attribute__((weak, alias("Default_Handler")));
void CAN1_RX0_IRQHandler         (void) __attribute__((weak, alias("Default_Handler")));
void CAN1_RX1_IRQHandler         (void) __attribute__((weak, alias("Default_Handler")));
void CAN1_SCE_IRQHandler         (void) __attribute__((weak, alias("Default_Handler")));
void EXTI9_5_IRQHandler          (void) __attribute__((weak, alias("Default_Handler")));
void TIM1_BRK_TIM9_IRQHandler    (void) __attribute__((weak, alias("Default_Handler")));
void TIM1_UP_TIM10_IRQHandler    (void) __attribute__((weak, alias("Default_Handler")));
void TIM1_TRG_COM_TIM11_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler          (void) __attribute__((weak, alias("Default_Handler")));
void TIM2_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void TIM3_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void TIM4_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void I2C1_EV_IRQHandler          (void) __attribute__((weak, alias("Default_Handler")));
void I2C1_ER_IRQHandler          (void) __attribute__((weak, alias("Default_Handler")));
void I2C2_EV_IRQHandler          (void) __attribute__((weak, alias("Default_Handler")));
void I2C2_ER_IRQHandler          (void) __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void SPI2_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler           (void) __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler           (void) __attribute__((weak, alias("Default_Handler")));
void USART3_IRQHandler           (void) __attribute__((weak, alias("Default_Handler")));
void EXTI15_10_IRQHandler        (void) __attribute__((weak, alias("Default_Handler")));
void RTC_Alarm_IRQHandler        (void) __attribute__((weak, alias("Default_Handler")));
void OTG_FS_WKUP_IRQHandler      (void) __attribute__((weak, alias("Default_Handler")));
void TIM8_BRK_TIM12_IRQHandler   (void) __attribute__((weak, alias("Default_Handler")));
void TIM8_UP_TIM13_IRQHandler    (void) __attribute__((weak, alias("Default_Handler")));
void TIM8_TRG_COM_TIM14_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM8_CC_IRQHandler          (void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream7_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void FSMC_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void SDIO_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void TIM5_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void SPI3_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void UART4_IRQHandler            (void) __attribute__((weak, alias("Default_Handler")));
void UART5_IRQHandler            (void) __attribute__((weak, alias("Default_Handler")));
void TIM6_DAC_IRQHandler         (void) __attribute__((weak, alias("Default_Handler")));
void TIM7_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream0_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream1_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream2_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream3_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream4_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void ETH_IRQHandler              (void) __attribute__((weak, alias("Default_Handler")));
void ETH_WKUP_IRQHandler         (void) __attribute__((weak, alias("Default_Handler")));
void CAN2_TX_IRQHandler          (void) __attribute__((weak, alias("Default_Handler")));
void CAN2_RX0_IRQHandler         (void) __attribute__((weak, alias("Default_Handler")));
void CAN2_RX1_IRQHandler         (void) __attribute__((weak, alias("Default_Handler")));
void CAN2_SCE_IRQHandler         (void) __attribute__((weak, alias("Default_Handler")));
void OTG_FS_IRQHandler           (void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream5_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream6_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream7_IRQHandler     (void) __attribute__((weak, alias("Default_Handler")));
void USART6_IRQHandler           (void) __attribute__((weak, alias("Default_Handler")));
void I2C3_EV_IRQHandler          (void) __attribute__((weak, alias("Default_Handler")));
void I2C3_ER_IRQHandler          (void) __attribute__((weak, alias("Default_Handler")));
void OTG_HS_EP1_OUT_IRQHandler   (void) __attribute__((weak, alias("Default_Handler")));
void OTG_HS_EP1_IN_IRQHandler    (void) __attribute__((weak, alias("Default_Handler")));
void OTG_HS_WKUP_IRQHandler      (void) __attribute__((weak, alias("Default_Handler")));
void OTG_HS_IRQHandler           (void) __attribute__((weak, alias("Default_Handler")));
void DCMI_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void CRYP_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void HASH_RNG_IRQHandler         (void) __attribute__((weak, alias("Default_Handler")));
void FPU_IRQHandler              (void) __attribute__((weak, alias("Default_Handler")));

typedef void (*vector_t)(void);

__attribute__((section(".isr_vector"), used))
const vector_t vector_table[16 + 82] = {
    (vector_t)&_estack,           /*  0: başlangıç SP */
    Reset_Handler,                /*  1 */
    NMI_Handler,                  /*  2 */
    HardFault_Handler,            /*  3 */
    MemManage_Handler,            /*  4 */
    BusFault_Handler,             /*  5 */
    UsageFault_Handler,           /*  6 */
    0, 0, 0, 0,                   /*  7-10: ayrılmış */
    SVC_Handler,                  /* 11 */
    DebugMon_Handler,             /* 12 */
    0,                            /* 13: ayrılmış */
    PendSV_Handler,               /* 14 */
    SysTick_Handler,              /* 15 */
    WWDG_IRQHandler,              /* 16: IRQ0  */
    PVD_IRQHandler,               /* 17: IRQ1  */
    TAMP_STAMP_IRQHandler,        /* 18: IRQ2  */
    RTC_WKUP_IRQHandler,          /* 19: IRQ3  */
    FLASH_IRQHandler,             /* 20: IRQ4  */
    RCC_IRQHandler,               /* 21: IRQ5  */
    EXTI0_IRQHandler,             /* 22: IRQ6  */
    EXTI1_IRQHandler,             /* 23: IRQ7  */
    EXTI2_IRQHandler,             /* 24: IRQ8  */
    EXTI3_IRQHandler,             /* 25: IRQ9  */
    EXTI4_IRQHandler,             /* 26: IRQ10 */
    DMA1_Stream0_IRQHandler,      /* 27: IRQ11 */
    DMA1_Stream1_IRQHandler,      /* 28: IRQ12 */
    DMA1_Stream2_IRQHandler,      /* 29: IRQ13 */
    DMA1_Stream3_IRQHandler,      /* 30: IRQ14 */
    DMA1_Stream4_IRQHandler,      /* 31: IRQ15 */
    DMA1_Stream5_IRQHandler,      /* 32: IRQ16 */
    DMA1_Stream6_IRQHandler,      /* 33: IRQ17 */
    ADC_IRQHandler,               /* 34: IRQ18 */
    CAN1_TX_IRQHandler,           /* 35: IRQ19 */
    CAN1_RX0_IRQHandler,          /* 36: IRQ20 */
    CAN1_RX1_IRQHandler,          /* 37: IRQ21 */
    CAN1_SCE_IRQHandler,          /* 38: IRQ22 */
    EXTI9_5_IRQHandler,           /* 39: IRQ23 */
    TIM1_BRK_TIM9_IRQHandler,     /* 40: IRQ24 */
    TIM1_UP_TIM10_IRQHandler,     /* 41: IRQ25 */
    TIM1_TRG_COM_TIM11_IRQHandler,/* 42: IRQ26 */
    TIM1_CC_IRQHandler,           /* 43: IRQ27 */
    TIM2_IRQHandler,              /* 44: IRQ28 */
    TIM3_IRQHandler,              /* 45: IRQ29 */
    TIM4_IRQHandler,              /* 46: IRQ30 */
    I2C1_EV_IRQHandler,           /* 47: IRQ31 */
    I2C1_ER_IRQHandler,           /* 48: IRQ32 */
    I2C2_EV_IRQHandler,           /* 49: IRQ33 */
    I2C2_ER_IRQHandler,           /* 50: IRQ34 */
    SPI1_IRQHandler,              /* 51: IRQ35 */
    SPI2_IRQHandler,              /* 52: IRQ36 */
    USART1_IRQHandler,            /* 53: IRQ37 */
    USART2_IRQHandler,            /* 54: IRQ38 */
    USART3_IRQHandler,            /* 55: IRQ39 */
    EXTI15_10_IRQHandler,         /* 56: IRQ40 */
    RTC_Alarm_IRQHandler,         /* 57: IRQ41 */
    OTG_FS_WKUP_IRQHandler,       /* 58: IRQ42 */
    TIM8_BRK_TIM12_IRQHandler,    /* 59: IRQ43 */
    TIM8_UP_TIM13_IRQHandler,     /* 60: IRQ44 */
    TIM8_TRG_COM_TIM14_IRQHandler,/* 61: IRQ45 */
    TIM8_CC_IRQHandler,           /* 62: IRQ46 */
    DMA1_Stream7_IRQHandler,      /* 63: IRQ47 */
    FSMC_IRQHandler,              /* 64: IRQ48 */
    SDIO_IRQHandler,              /* 65: IRQ49 */
    TIM5_IRQHandler,              /* 66: IRQ50 */
    SPI3_IRQHandler,              /* 67: IRQ51 */
    UART4_IRQHandler,             /* 68: IRQ52 */
    UART5_IRQHandler,             /* 69: IRQ53 */
    TIM6_DAC_IRQHandler,          /* 70: IRQ54 */
    TIM7_IRQHandler,              /* 71: IRQ55 */
    DMA2_Stream0_IRQHandler,      /* 72: IRQ56 */
    DMA2_Stream1_IRQHandler,      /* 73: IRQ57 */
    DMA2_Stream2_IRQHandler,      /* 74: IRQ58 */
    DMA2_Stream3_IRQHandler,      /* 75: IRQ59 */
    DMA2_Stream4_IRQHandler,      /* 76: IRQ60 */
    ETH_IRQHandler,               /* 77: IRQ61 */
    ETH_WKUP_IRQHandler,          /* 78: IRQ62 */
    CAN2_TX_IRQHandler,           /* 79: IRQ63 */
    CAN2_RX0_IRQHandler,          /* 80: IRQ64 */
    CAN2_RX1_IRQHandler,          /* 81: IRQ65 */
    CAN2_SCE_IRQHandler,          /* 82: IRQ66 */
    OTG_FS_IRQHandler,            /* 83: IRQ67 */
    DMA2_Stream5_IRQHandler,      /* 84: IRQ68 */
    DMA2_Stream6_IRQHandler,      /* 85: IRQ69 */
    DMA2_Stream7_IRQHandler,      /* 86: IRQ70 */
    USART6_IRQHandler,            /* 87: IRQ71 */
    I2C3_EV_IRQHandler,           /* 88: IRQ72 */
    I2C3_ER_IRQHandler,           /* 89: IRQ73 */
    OTG_HS_EP1_OUT_IRQHandler,    /* 90: IRQ74 */
    OTG_HS_EP1_IN_IRQHandler,     /* 91: IRQ75 */
    OTG_HS_WKUP_IRQHandler,       /* 92: IRQ76 */
    OTG_HS_IRQHandler,            /* 93: IRQ77 */
    DCMI_IRQHandler,              /* 94: IRQ78 */
    CRYP_IRQHandler,              /* 95: IRQ79 */
    HASH_RNG_IRQHandler,          /* 96: IRQ80 */
    FPU_IRQHandler,               /* 97: IRQ81 */
};
