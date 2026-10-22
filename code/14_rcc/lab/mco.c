/*
 * mco.c — Lab 14.1 çözümü: SYSCLK'ı MCO2 (PC9) pininden dışarı vermek.
 *
 * 168 MHz'e çıkılır, SYSCLK / 4 = 42 MHz PC9'a verilir. Osiloskop veya yeterince hızlı
 * bir lojik analizörle PC9'da 42 MHz görülmeli. (MCO en çok 100 MHz olabilir: /1 olmaz.)
 * Hata olursa (HSE yok) 16 MHz / 4 = 4 MHz görülür.
 *
 *   make mco.elf
 *   make flash
 */
#include "rcc.h"

int main(void)
{
    (void)rcc_init_168mhz();
    rcc_mco2_sysclk(4u);                /* PC9 = SYSCLK / 4 */

    for (;;) {
    }
}
