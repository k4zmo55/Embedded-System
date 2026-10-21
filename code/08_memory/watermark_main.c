/*
 * watermark_main.c — Kartta stack boyama (Bölüm 8.3).
 *
 * main() başında stack bölgesinin şu an kullanılmayan kısmı boyanır. Sonra 200 düğümlü bir
 * liste özyinelemeyle toplanır. En yüksek kullanım g_stack_used değişkenine yazılır; değeri
 * GDB ile okunur (Bölüm 37):  (gdb) print g_stack_used
 *
 * Yeşil LED: kullanım ayrılan alanın %75'inin altında. Kırmızı LED: üstünde (tehlike).
 */
#include <stdint.h>
#include <stddef.h>
#include "stack_watermark.h"
#include "../drivers/stm32f407xx.h"

extern uint32_t _sstack[], _estack[];             /* linker.ld */

struct node {
    int32_t      value;
    struct node *next;
};

#define NODES 200
static struct node s_pool[NODES];

volatile size_t  g_stack_used;
volatile int32_t g_sum;

__attribute__((noinline)) static int32_t sum_rec(const struct node *n)
{
    if (n == NULL) {
        return 0;
    }
    return n->value + sum_rec(n->next);
}

static inline uint32_t *current_sp(void)
{
    uint32_t *sp;
    __asm__ volatile("mov %0, sp" : "=r"(sp));
    return sp;
}

int main(void)
{
    /* SP'nin 64 byte altına kadar boya: main'in kendi çerçevesine dokunma */
    stack_paint(_sstack, current_sp() - 16);

    for (int i = 0; i < NODES; i++) {
        s_pool[i].value = i;
        s_pool[i].next = (i + 1 < NODES) ? &s_pool[i + 1] : NULL;
    }
    g_sum = sum_rec(&s_pool[0]);

    g_stack_used = stack_high_water(_sstack, _estack);
    size_t limit = (size_t)(_estack - _sstack) * sizeof(uint32_t);

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;
    (void)RCC->AHB1ENR;
    uint32_t pin = (g_stack_used < limit * 3u / 4u) ? 12u : 14u;   /* yeşil : kırmızı */
    GPIOD->MODER = (GPIOD->MODER & ~GPIO_MODER_Msk(pin)) | (GPIO_MODER_OUTPUT << GPIO_MODER_Pos(pin));
    GPIOD->BSRR = GPIO_BSRR_BS(pin);

    for (;;) {
    }
}
