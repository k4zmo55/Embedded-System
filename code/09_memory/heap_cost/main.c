/*
 * main.c — malloc kullanmanın kod boyutuna etkisi (Bölüm 8.4).
 *
 *   make            iki program: static.elf (statik dizi) ve heap.elf (malloc/free)
 *
 * İki program aynı işi yapar: 16 örnekten oluşan bir tamponu doldurup toplar.
 */
#include <stdint.h>
#include <stddef.h>
#ifdef USE_HEAP
#include <stdlib.h>
#endif

#define N 16

volatile uint32_t g_result;                 /* sonuç GDB ile okunabilsin */

int main(void)
{
#ifdef USE_HEAP
    uint32_t *buf = malloc(N * sizeof(uint32_t));
    if (buf == NULL) {
        for (;;) {                          /* bellek yetmedi */
        }
    }
#else
    static uint32_t buf[N];
#endif
    uint32_t sum = 0;
    for (uint32_t i = 0; i < N; i++) {
        buf[i] = i * i;
    }
    for (uint32_t i = 0; i < N; i++) {
        sum += buf[i];
    }
    g_result = sum;
#ifdef USE_HEAP
    free(buf);
#endif
    for (;;) {
    }
}
