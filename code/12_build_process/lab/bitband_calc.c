/*
 * bitband_calc.c — Lab 12.1 çözümü: bit-band alias adreslerini derleme anında doğrular.
 *
 *   make bitband_calc      derlenirse bütün cevaplar doğrudur
 */
#include <stdint.h>

#define PERIPH_BB_BASE    0x40000000u
#define PERIPH_BB_ALIAS   0x42000000u
#define SRAM_BB_BASE      0x20000000u
#define SRAM_BB_ALIAS     0x22000000u

#define BB_PERIPH(addr, bit)  (PERIPH_BB_ALIAS + ((addr) - PERIPH_BB_BASE) * 32u + (bit) * 4u)
#define BB_SRAM(addr, bit)    (SRAM_BB_ALIAS + ((addr) - SRAM_BB_BASE) * 32u + (bit) * 4u)

/* (a) GPIOA_IDR (0x4002 0010), bit 0: butonun durumu */
_Static_assert(BB_PERIPH(0x40020010u, 0u) == 0x42400200u, "(a)");

/* (b) RCC_AHB1ENR (0x4002 3830), bit 3: GPIODEN */
_Static_assert(BB_PERIPH(0x40023830u, 3u) == 0x4247060Cu, "(b)");

/* (c) SRAM'deki 0x2000 0004 adresli değişkenin bit 7'si */
_Static_assert(BB_SRAM(0x20000004u, 7u) == 0x2200009Cu, "(c)");

int bitband_calc_ok;    /* boş derleme biriminden kaçınmak için */
