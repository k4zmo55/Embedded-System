/*
 * startup.c — Bölüm 6 için açılış kodu (Bölüm 1'dekinin genişletilmiş hali).
 *
 * Reset_Handler artık C'nin vaadini yerine getiriyor:
 *   - ilk değerli global/static değişkenler (.data) Flash'tan RAM'e kopyalanır
 *   - ilk değersiz olanlar (.bss) sıfırlanır
 * Vektör tablosunda Cortex-M'nin ilk 16 girişi var; SysTick (15) kullanılabilir.
 * Tam startup kodu ve vektör tablosunun bütün IRQ'ları Bölüm 13'te.
 */
#include <stdint.h>

extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;
int main(void);

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata) {            /* .data: Flash -> RAM */
        *dst++ = *src++;
    }
    for (dst = &_sbss; dst < &_ebss; dst++) {   /* .bss = 0 */
        *dst = 0;
    }
    main();
    for (;;) {
    }
}

void Default_Handler(void)
{
    for (;;) {                         /* beklenmeyen istisna: burada dur, GDB ile bak */
    }
}

/* weak: uygulama aynı adla bir fonksiyon yazarsa o kullanılır (Bölüm 10 ve 13) */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));

typedef void (*vector_t)(void);

__attribute__((section(".isr_vector"), used))
const vector_t vector_table[16] = {
    (vector_t)&_estack,     /*  0: başlangıç SP       */
    Reset_Handler,          /*  1: Reset              */
    NMI_Handler,            /*  2: NMI                */
    HardFault_Handler,      /*  3: HardFault          */
    MemManage_Handler,      /*  4: MemManage          */
    BusFault_Handler,       /*  5: BusFault           */
    UsageFault_Handler,     /*  6: UsageFault         */
    0, 0, 0, 0,             /*  7-10: ayrılmış        */
    SVC_Handler,            /* 11: SVCall             */
    DebugMon_Handler,       /* 12: Debug monitor      */
    0,                      /* 13: ayrılmış           */
    PendSV_Handler,         /* 14: PendSV             */
    SysTick_Handler,        /* 15: SysTick            */
};
