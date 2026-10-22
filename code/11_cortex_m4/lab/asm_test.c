/*
 * asm_test.c — Bölüm 11 mini proje: asm_sum'u C'den çağırmak.
 *
 *   make asm_test.elf     C ve assembly birlikte derlenip bağlanır
 * Kartta: GDB ile "print g_sum" -> 150 olmalı.
 */
#include <stdint.h>

int32_t asm_sum(const int32_t *a, uint32_t n);

volatile int32_t g_sum;

int main(void)
{
    static const int32_t data[5] = { 10, 20, 30, 40, 50 };
    g_sum = asm_sum(data, 5);
    for (;;) {
    }
}
