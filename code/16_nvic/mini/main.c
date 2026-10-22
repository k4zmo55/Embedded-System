/*
 * main.c — Bölüm 16 mini proje: iki kesmeyle iç içe geçme (nesting) deneyi.
 *
 * Çevre birimi gerekmez: EXTI1 ve EXTI2 kesmeleri NVIC'te yazılımla "bekliyor" yapılır
 * (nvic_set_pending). Kesmelerin girişi ve çıkışı g_log'a bir harfle yazılır:
 *   A = EXTI1 girdi, a = EXTI1 çıktı, B = EXTI2 girdi, b = EXTI2 çıktı
 *   * = EXTI2 çalışırken EXTI1 de aktifti (IABR)
 *
 * Deney 1: EXTI1 öncelik 10, EXTI2 öncelik 5 (daha yüksek). EXTI1, EXTI2'yi tetikler.
 *          EXTI2 hemen araya girer (preemption)        -> beklenen "AB*ba"
 * Deney 2: Öncelikler ters. EXTI2 bekler, EXTI1 bitince başlar (tail-chaining) -> "AaBb"
 *
 * İki deney de beklendiği gibiyse yeşil, değilse kırmızı LED yanar. GDB: print g_log
 *
 *   make          nesting.elf
 *   make flash
 */
#include <stdint.h>
#include "board.h"
#include "cm4.h"
#include "gpio.h"
#include "nvic.h"

#define IRQ_A   EXTI1_IRQn
#define IRQ_B   EXTI2_IRQn

char g_log[2][8];                       /* her deneyin olay dizisi */
static volatile uint32_t s_run;         /* hangi deney: 0 veya 1 */
static volatile uint32_t s_len;

static void log_event(char c)
{
    if (s_len < sizeof g_log[0] - 1u) {
        g_log[s_run][s_len++] = c;
    }
}

void EXTI1_IRQHandler(void)
{
    log_event('A');
    nvic_set_pending(IRQ_B);            /* diğer kesmeyi tetikle */
    __DSB();                            /* yazma NVIC'e ulaşsın */
    __ISB();                            /* öncelikliyse burada araya girsin */
    log_event('a');
}

void EXTI2_IRQHandler(void)
{
    log_event('B');
    if (nvic_is_active(IRQ_A)) {
        log_event('*');                 /* EXTI1 yarıda kaldı: iki kesme birden aktif */
    }
    log_event('b');
}

static int str_eq(const char *a, const char *b)     /* -nostdlib: strcmp yok */
{
    while (*a != '\0' && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

static void experiment(uint32_t run, uint32_t prio_a, uint32_t prio_b)
{
    const nvic_irq_config_t a = { .priority = (uint8_t)prio_a, .enable = 1 };
    const nvic_irq_config_t b = { .priority = (uint8_t)prio_b, .enable = 1 };

    s_run = run;
    s_len = 0;
    (void)nvic_irq_init(IRQ_A, &a);
    (void)nvic_irq_init(IRQ_B, &b);

    nvic_set_pending(IRQ_A);            /* deneyi başlat */
    __DSB();
    __ISB();
    /* buraya dönüldüğünde iki kesme de bitmiştir */
    nvic_disable(IRQ_A);
    nvic_disable(IRQ_B);
}

int main(void)
{
    const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };
    (void)gpio_init(LED_GREEN, &out);
    (void)gpio_init(LED_RED, &out);

    experiment(0, 10, 5);               /* B daha öncelikli: iç içe */
    experiment(1, 5, 10);               /* A daha öncelikli: sırayla */

    int ok = str_eq(g_log[0], "AB*ba") && str_eq(g_log[1], "AaBb");
    gpio_write(ok ? LED_GREEN : LED_RED, 1);

    for (;;) {
        __WFI();                        /* yapacak iş yok: kesme gelene kadar uyu */
    }
}
