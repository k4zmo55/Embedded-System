"""Bölüm 13: RM0090 Table 62'den (sources/text/rm0090.txt) tam vektör tablolu
code/13_linker_startup/common/startup.c dosyasını üretir.

Kullanım: python tools/gen_startup.py
"""
import re
from pathlib import Path

ROOT = Path(r"C:\Users\mehme\Desktop\Embedded_System")
text = (ROOT / "sources/text/rm0090.txt").read_text(encoding="utf-8").splitlines()
irqs = {}
for ln in text[19464:19660]:
    m = re.match(r"^\s*(\d+) +(\d+) +settable +([A-Za-z0-9_]+)", ln)
    if m:
        pos = int(m.group(1))
        irqs.setdefault(pos, m.group(3))
assert sorted(irqs) == list(range(82)), sorted(irqs)
names = [irqs[i] + "_IRQHandler" for i in range(82)]

decl = "\n".join(f"void {n:<28}(void) __attribute__((weak, alias(\"Default_Handler\")));" for n in names)
table = "\n".join(f"    {n + ',':<30}/* {16 + i:2d}: IRQ{i:<2d} */" for i, n in enumerate(names))

src = f'''/*
 * startup.c — STM32F407 için tam açılış kodu (Bölüm 13).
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
{{
    SCB_CPACR |= (0xFu << 20);
    __asm__ volatile("dsb\\n\\tisb");
}}

void Reset_Handler(void)
{{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata) {{             /* 1. .data (ve .ramfunc): Flash -> RAM */
        *dst++ = *src++;
    }}
    for (dst = &_sbss; dst < &_ebss; dst++) {{   /* 2. .bss = 0 */
        *dst = 0;
    }}
    SystemInit();                       /* 3. sistem ayarları */
    main();                             /* 4. uygulama */
    for (;;) {{
    }}
}}

void Default_Handler(void)
{{
    for (;;) {{                          /* beklenmeyen kesme: burada dur, GDB ile bak */
    }}
}}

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
{decl}

typedef void (*vector_t)(void);

__attribute__((section(".isr_vector"), used))
const vector_t vector_table[16 + 82] = {{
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
{table}
}};
'''
(ROOT / "code/13_linker_startup/common/startup.c").write_text(src, encoding="utf-8")
print(len(names), names[:3], names[-3:])
