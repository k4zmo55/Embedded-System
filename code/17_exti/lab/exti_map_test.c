/*
 * exti_map_test.c — Lab 17.2 çözümü: hat -> kesme ve hat -> SYSCFG_EXTICR hesabını test eder.
 *
 * exti.h'deki yardımcılar donanıma dokunmadığı için host'ta çalışır. Her hat için hangi
 * NVIC kesmesine ve hangi EXTICR alanına düştüğünü yazar, RM0090'daki değerlerle karşılaştırır.
 *
 *   make exti_map_test
 *   ./exti_map_test
 */
#include <stdio.h>
#include "exti.h"

int main(void)
{
    /* RM0090 Table 62: EXTI0..4 = IRQ 6..10, EXTI9_5 = 23, EXTI15_10 = 40 */
    static const int expect_irq[16] = { 6, 7, 8, 9, 10, 23, 23, 23, 23, 23,
                                        40, 40, 40, 40, 40, 40 };
    int fails = 0;

    printf("hat  IRQ  işleyici     SYSCFG_EXTICRn  bit\n");
    for (uint32_t line = 0; line < 16u; line++) {
        int irq = (int)exti_irq_of_line(line);
        char name[12];
        if (line <= 4u) {
            snprintf(name, sizeof name, "EXTI%lu", (unsigned long)line);
        } else {
            snprintf(name, sizeof name, "%s", line <= 9u ? "EXTI9_5" : "EXTI15_10");
        }
        int ok = (irq == expect_irq[line]);
        fails += !ok;
        printf("%3lu  %3d  %-12s %8lu        %2lu:%-2lu%s\n", (unsigned long)line, irq, name,
               (unsigned long)(exti_cr_index(line) + 1u),
               (unsigned long)(exti_cr_shift(line) + 3u), (unsigned long)exti_cr_shift(line),
               ok ? "" : "   <-- HATA");
    }
    printf("%s\n", fails ? "BAŞARISIZ" : "Hepsi geçti.");
    return fails != 0;
}
