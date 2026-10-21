/*
 * startup.c — En küçük açılış kodu.
 *
 * Cortex-M4 reset'ten çıkınca vektör tablosunun ilk iki girişini okur:
 *   0x0800 0000: başlangıç stack işaretçisi (SP)
 *   0x0800 0004: Reset_Handler'ın adresi
 * Bu programda global değişken olmadığı için .data/.bss hazırlığı yok;
 * tam startup kodu Bölüm 14'te yazılır.
 */
#include <stdint.h>

extern uint32_t _estack;               /* linker.ld'de tanımlı: RAM'in sonu */
int main(void);

void Reset_Handler(void)
{
    main();
    for (;;) {
        /* main'den dönülürse burada kal */
    }
}

typedef void (*vector_t)(void);

__attribute__((section(".isr_vector"), used))
const vector_t vector_table[] = {
    (vector_t)&_estack,                /* 0: başlangıç SP değeri */
    Reset_Handler,                     /* 1: reset vektörü */
};
