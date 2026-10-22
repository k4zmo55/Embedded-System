/*
 * startup.c — STM32F407 için açılış kodu (Bölüm 2).
 *
 * Reset'ten sonra işlemci iki şey yapar:
 *   1. Flash'ın ilk kelimesini SP'ye yükler   -> _estack (linker.ld)
 *   2. İkinci kelimedeki adrese atlar          -> Reset_Handler
 * Reset_Handler, C programının beklediği ortamı hazırlar:
 *   .data'yı Flash'tan RAM'e kopyalar, .bss'i sıfırlar, main'i çağırır.
 *
 * Derleme: Makefile veya CMakeLists.txt diğer kaynaklarla birlikte derler.
 */
#include <stdint.h>

/* linker.ld'nin tanımladığı semboller. Bunların değeri değil ADRESİ kullanılır. */
extern uint32_t _estack;                /* RAM'in sonu: stack'in tepesi */
extern uint32_t _sidata;                /* .data'nın Flash'taki kopyasının başı */
extern uint32_t _sdata, _edata;         /* .data'nın RAM'deki başı ve sonu */
extern uint32_t _sbss, _ebss;           /* .bss'in RAM'deki başı ve sonu */

int main(void);

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata) {             /* 1. .data: ilk değerleri Flash'tan RAM'e kopyala */
        *dst++ = *src++;
    }
    for (dst = &_sbss; dst < &_ebss; dst++) {   /* 2. .bss: sıfırla */
        *dst = 0;
    }
    main();                             /* 3. uygulamayı başlat */
    for (;;) {                          /* main dönerse burada kal */
    }
}

void Default_Handler(void)
{
    for (;;) {                          /* beklenmeyen istisna: burada dur, GDB ile bak */
    }
}

/* weak: uygulamada aynı adlı bir fonksiyon varsa o kullanılır, yoksa Default_Handler */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));

typedef void (*vector_t)(void);         /* "parametresiz, değer döndürmeyen fonksiyonun adresi" */

/* Vektör tablosu: .isr_vector bölümüne konur, linker.ld onu Flash'ın en başına yerleştirir */
__attribute__((section(".isr_vector"), used))
const vector_t vector_table[16] = {
    (vector_t)&_estack,     /*  0: başlangıç SP değeri */
    Reset_Handler,          /*  1: Reset               */
    NMI_Handler,            /*  2: NMI                 */
    HardFault_Handler,      /*  3: HardFault           */
    MemManage_Handler,      /*  4: MemManage           */
    BusFault_Handler,       /*  5: BusFault            */
    UsageFault_Handler,     /*  6: UsageFault          */
    0, 0, 0, 0,             /*  7-10: ayrılmış         */
    SVC_Handler,            /* 11: SVCall              */
    DebugMon_Handler,       /* 12: Debug monitor       */
    0,                      /* 13: ayrılmış            */
    PendSV_Handler,         /* 14: PendSV              */
    SysTick_Handler,        /* 15: SysTick             */
    /* 16 ve sonrası: çevre birimi kesmeleri (IRQ0...). Kesmeler bölümünde eklenecek. */
};
