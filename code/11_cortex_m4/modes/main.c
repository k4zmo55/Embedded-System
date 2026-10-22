/*
 * main.c — Bölüm 11 mini projesi: çalışma modları, iki stack işaretçisi ve EXC_RETURN.
 *
 * Adımlar (her adımın sonucu g_report'a yazılır, GDB ile okunur: print/x g_report):
 *   1) Reset sonrası: Thread modu, yetkili, MSP.               CONTROL = 0
 *   2) Ayrı bir görev stack'i hazırla, PSP'ye geç ve task()'a atla. CONTROL = 2 (SPSEL)
 *   3) svc #0: Handler modunda IPSR = 11 (SVCall), LR = EXC_RETURN = 0xFFFFFFFD
 *      (Thread'e dön, PSP kullan, FPU çerçevesi yok); stack çerçevesindeki R0 argümanı okunur.
 *   4) Yetkisiz moda in (CONTROL.nPRIV = 1). Yetkisiz kod CONTROL'ü geri yazamaz.
 *   5) svc #1: Handler (her zaman yetkili) nPRIV'i temizler; görev yeniden yetkili olur.
 * Bütün beklenen değerler tutarsa yeşil LED (PD12), tutmazsa kırmızı LED (PD14) yanar.
 *
 *   make            modes.elf
 *   make lst        start_on_psp, SVC_Handler ve task'ın assembly'si
 *   make flash      karta yükler
 */
#include <stdint.h>
#include "../core_regs.h"
#include "../../drivers/stm32f407xx.h"

struct report {
    uint32_t control_reset;     /* 1) */
    uint32_t msp_reset;
    uint32_t control_task;      /* 2) */
    uint32_t sp_task;
    uint32_t psp_task;
    uint32_t svc_ipsr;          /* 3) */
    uint32_t svc_exc_return;
    uint32_t svc_arg;
    uint32_t svc_number;
    uint32_t control_unpriv;    /* 4) */
    uint32_t control_after_try;
    uint32_t control_repriv;    /* 5) */
    uint32_t ok;
};

volatile struct report g_report;

#define TASK_STACK_WORDS 256
static uint32_t s_task_stack[TASK_STACK_WORDS] __attribute__((aligned(8)));

/* ------------------------------------------------------------------ */
/* SVC: işleyici hangi stack'te çerçeve olduğunu EXC_RETURN'ün bit 2'sinden anlar */
/* ------------------------------------------------------------------ */
void svc_handler_c(uint32_t *frame, uint32_t exc_return);

__attribute__((naked)) void SVC_Handler(void)
{
    __asm__ volatile(
        "tst   lr, #4          \n"   /* EXC_RETURN bit 2: 0 = MSP, 1 = PSP */
        "ite   eq              \n"
        "mrseq r0, msp         \n"
        "mrsne r0, psp         \n"   /* r0 = istisna çerçevesinin adresi */
        "mov   r1, lr          \n"   /* r1 = EXC_RETURN */
        "b     svc_handler_c   \n"); /* LR değişmedi: C fonksiyonu dönünce istisnadan çıkılır */
}

void svc_handler_c(uint32_t *frame, uint32_t exc_return)
{
    /* Çerçeve: [0]R0 [1]R1 [2]R2 [3]R3 [4]R12 [5]LR [6]PC [7]xPSR (PM0214 Figure 12) */
    const uint16_t *svc_insn = (const uint16_t *)(frame[6] - 2u);  /* PC: svc'den sonraki komut */
    uint32_t number = *svc_insn & 0xFFu;                            /* "svc #imm8" */

    if (number == 0u) {
        g_report.svc_ipsr = __get_IPSR();
        g_report.svc_exc_return = exc_return;
        g_report.svc_arg = frame[0];
        g_report.svc_number = number;
    } else if (number == 1u) {
        __set_CONTROL(__get_CONTROL() & ~CONTROL_nPRIV);           /* yetkiyi geri ver */
    }
}

/* svc #n, argüman R0'da */
#define SVC_CALL(n, arg)                                                 \
    do {                                                                 \
        register uint32_t r0_ __asm__("r0") = (arg);                     \
        __asm__ volatile("svc %[num]" : "+r"(r0_) : [num] "i"(n) : "memory"); \
    } while (0)

/* ------------------------------------------------------------------ */
/* Görev: PSP üzerinde çalışır, geri dönmez                              */
/* ------------------------------------------------------------------ */
static void led_on(uint32_t pin)
{
    GPIOD->MODER = (GPIOD->MODER & ~GPIO_MODER_Msk(pin)) | (GPIO_MODER_OUTPUT << GPIO_MODER_Pos(pin));
    GPIOD->BSRR = GPIO_BSRR_BS(pin);
}

__attribute__((noreturn)) void task(void)
{
    g_report.control_task = __get_CONTROL();       /* 2) SPSEL = 1 */
    g_report.sp_task = __get_SP();
    g_report.psp_task = __get_PSP();

    SVC_CALL(0, 0x1234u);                          /* 3) */

    __set_CONTROL(__get_CONTROL() | CONTROL_nPRIV);/* 4) yetkisiz moda in */
    g_report.control_unpriv = __get_CONTROL();
    __set_CONTROL(0u);                             /* yetkisizken CONTROL'e yazmak etkisiz */
    g_report.control_after_try = __get_CONTROL();

    SVC_CALL(1, 0u);                               /* 5) */
    g_report.control_repriv = __get_CONTROL();

    const uint32_t top = (uint32_t)&s_task_stack[TASK_STACK_WORDS];
    g_report.ok = g_report.control_reset == 0u
               && g_report.control_task == CONTROL_SPSEL
               && g_report.sp_task == g_report.psp_task
               && g_report.psp_task <= top && g_report.psp_task >= top - 64u
               && g_report.svc_ipsr == 11u
               && g_report.svc_exc_return == 0xFFFFFFFDu
               && g_report.svc_arg == 0x1234u
               && g_report.control_unpriv == (CONTROL_SPSEL | CONTROL_nPRIV)
               && g_report.control_after_try == (CONTROL_SPSEL | CONTROL_nPRIV)
               && g_report.control_repriv == CONTROL_SPSEL;

    led_on(g_report.ok ? 12u : 14u);               /* yeşil : kırmızı */
    for (;;) {
    }
}

/* PSP'yi hazırla, Thread modunda PSP'ye geç ve fn'e atla. Naked: derleyici bu sırada
 * stack'e dokunmasın (C kodu SP değişirken kendi çerçevesini kaybederdi). */
__attribute__((naked, noreturn)) void start_on_psp(uint32_t psp_top __attribute__((unused)),
                                                   void (*fn)(void) __attribute__((unused)))
{
    __asm__ volatile(
        "msr  psp, r0       \n"   /* PSP = görev stack'inin tepesi */
        "movs r2, #2        \n"
        "msr  control, r2   \n"   /* SPSEL = 1: Thread modu artık PSP kullanır */
        "isb                \n"   /* yeni stack ayarı sonraki komutlarda geçerli olsun */
        "bx   r1            \n"); /* fn'e atla (Thumb biti zaten 1) */
}

int main(void)
{
    g_report.control_reset = __get_CONTROL();       /* 1) */
    g_report.msp_reset = __get_MSP();

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;        /* LED'ler için, yetkili moddayken */
    (void)RCC->AHB1ENR;

    start_on_psp((uint32_t)&s_task_stack[TASK_STACK_WORDS], task);
}
