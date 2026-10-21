/*
 * bitops_demo.c — SET, CLEAR, TOGGLE, CHECK ve çok bitli alan işlemlerini bir
 * "sahte register" (sıradan bir değişken) üzerinde adım adım gösterir (Bölüm 4.2–4.4).
 *
 * Derleme: make bitops_demo    Çalıştırma: ./bitops_demo
 */
#include <stdio.h>
#include <stdint.h>
#include "bitops.h"

/* 32 bitlik değeri 4'erli gruplar halinde ikilik yazdırır */
static void print_bin(const char *label, uint32_t v)
{
    printf("%-26s 0x%08lX  ", label, (unsigned long)v);
    for (int i = 31; i >= 0; i--) {
        putchar((v >> i) & 1u ? '1' : '0');
        if (i % 4 == 0 && i != 0) {
            putchar(' ');
        }
    }
    putchar('\n');
}

/* RM0090 8.4.1: GPIOx_MODER, pin y için alan 2y+1:2y */
#define GPIO_MODER_Pos(pin)     ((pin) * 2u)
#define GPIO_MODER_Msk(pin)     (0x3u << GPIO_MODER_Pos(pin))
#define GPIO_MODE_INPUT         0x0u
#define GPIO_MODE_OUTPUT        0x1u
#define GPIO_MODE_AF            0x2u
#define GPIO_MODE_ANALOG        0x3u

int main(void)
{
    uint32_t reg = 0xA8000000u;                 /* GPIOA_MODER reset değeri */

    print_bin("baslangic", reg);

    SET_BITS(reg, BIT(0));                      /* bit 0 = 1 */
    print_bin("SET bit 0", reg);

    CLEAR_BITS(reg, BIT(31));                   /* bit 31 = 0 */
    print_bin("CLEAR bit 31", reg);

    TOGGLE_BITS(reg, BIT(4) | BIT(5));          /* bit 4 ve 5 terslenir */
    print_bin("TOGGLE bit 5:4", reg);

    printf("%-26s %s\n", "CHECK bit 29",
           READ_BITS(reg, BIT(29)) ? "1 (kurulu)" : "0 (temiz)");

    /* Çok bitli alan: PA5'i (MODER5, bit 11:10) alternate function yap */
    reg = 0xA8000000u;
    FIELD_SET(reg, GPIO_MODER_Msk(5), GPIO_MODER_Pos(5), GPIO_MODE_AF);
    print_bin("MODER5 = 10 (AF)", reg);

    /* Aynı alanı analog yap, sonra oku */
    FIELD_SET(reg, GPIO_MODER_Msk(5), GPIO_MODER_Pos(5), GPIO_MODE_ANALOG);
    print_bin("MODER5 = 11 (analog)", reg);
    printf("%-26s %lu\n", "FIELD_GET MODER5",
           (unsigned long)FIELD_GET(reg, GPIO_MODER_Msk(5), GPIO_MODER_Pos(5)));
    printf("%-26s %lu\n", "FIELD_GET MODER14",
           (unsigned long)FIELD_GET(reg, GPIO_MODER_Msk(14), GPIO_MODER_Pos(14)));

    print_bin("BITS_MASK(15, 8)", BITS_MASK(15, 8));
    print_bin("BITS_MASK(31, 0)", BITS_MASK(31, 0));
    return 0;
}
