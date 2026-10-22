/*
 * main.c — Bölüm 3 mini projesi: yonganın "kimlik kartını" okur.
 *
 * Belgeden bulunan adresler:
 *   DBGMCU_IDCODE  0xE004 2000  RM0090 38.6.1: DEV_ID[11:0] = 0x413, REV_ID[31:16]
 *   F_SIZE         0x1FFF 7A22  RM0090 39.2: Flash boyutu (KB), 16 bit
 *   UID            0x1FFF 7A10  RM0090 39.1: 96 bitlik benzersiz kimlik (3 word)
 *
 * Sonuç LED'lerle gösterilir, ayrıntısı GDB ile okunur (info değişkeni):
 *   LD4 yeşil   : DEV_ID = 0x413 (STM32F405/407/415/417)
 *   LD5 kırmızı : DEV_ID beklenenden farklı
 *   LD3 turuncu : Flash 1024 KB
 *   LD6 mavi    : program çalışıyor (yanıp söner)
 *
 * Derleme: make        Karta yükleme: make flash
 */
#include <stdint.h>

#define RCC_AHB1ENR    (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER    (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR      (*(volatile uint32_t *)0x40020C14u)

#define DBGMCU_IDCODE  (*(volatile uint32_t *)0xE0042000u)
#define FLASH_SIZE_KB  (*(volatile uint16_t *)0x1FFF7A22u)   /* 16 bitlik alan */
#define UID_BASE       ((volatile uint32_t *)0x1FFF7A10u)

#define LED_GREEN      12u
#define LED_ORANGE     13u
#define LED_RED        14u
#define LED_BLUE       15u

struct chip_info {
    uint32_t dev_id;       /* DEV_ID[11:0]  */
    uint32_t rev_id;       /* REV_ID[15:0]  */
    uint32_t flash_kb;     /* F_SIZE        */
    uint32_t uid[3];       /* UID[95:0]     */
};

static void delay(volatile uint32_t count)
{
    while (count--) {
    }
}

int main(void)
{
    /* Yerel değişken: Bölüm 1'in en küçük startup kodu .data/.bss hazırlamıyor. */
    struct chip_info info;
    uint32_t idcode = DBGMCU_IDCODE;

    info.dev_id   = idcode & 0xFFFu;           /* bit 11:0  */
    info.rev_id   = idcode >> 16;              /* bit 31:16 */
    info.flash_kb = FLASH_SIZE_KB;
    for (uint32_t i = 0; i < 3u; i++) {
        info.uid[i] = UID_BASE[i];
    }

    RCC_AHB1ENR |= (1u << 3);                  /* GPIODEN */
    (void)RCC_AHB1ENR;                         /* ES0182 2.2.13: saat açıldıktan sonra
                                                  bir okuma ile bekle */
    GPIOD_MODER &= ~0xFF000000u;
    GPIOD_MODER |=  0x55000000u;               /* PD12..PD15 çıkış */

    if (info.dev_id == 0x413u) {
        GPIOD_ODR |= (1u << LED_GREEN);
    } else {
        GPIOD_ODR |= (1u << LED_RED);
    }
    if (info.flash_kb == 1024u) {
        GPIOD_ODR |= (1u << LED_ORANGE);
    }

    for (;;) {
        GPIOD_ODR ^= (1u << LED_BLUE);         /* kalp atışı */
        delay(800000);
    }
}
