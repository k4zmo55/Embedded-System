/*
 * main.c — Bölüm 13 mini proje: "Kaç kez reset oldum?"
 *
 * Sayaç .noinit section'ında: startup onu ne kopyalar ne sıfırlar, bu yüzden reset
 * butonuna (B2) basınca değeri korunur. Kart ilk kez enerjilendiğinde RAM'de rastgele
 * değerler olur; bunu ayırt etmek için sayacın yanında bir "imza" (magic) tutulur.
 *
 * Sayacın alt 4 biti LED'lerde ikilik olarak gösterilir:
 *   yeşil = bit 0, turuncu = bit 1, kırmızı = bit 2, mavi = bit 3
 *
 *   make          resetcount.elf
 *   make flash
 */
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

#define NOINIT        __attribute__((section(".noinit")))
#define BOOT_MAGIC    0xB007C0DEu       /* "ilk açılış değil" imzası */

typedef struct {
    uint32_t magic;
    uint32_t count;
} boot_info_t;

NOINIT boot_info_t g_boot;

static void leds_init(void)
{
    RCC_AHB1ENR |= (1u << 3);                           /* GPIODEN = 1 */
    GPIOD_MODER = (GPIOD_MODER & ~(0xFFu << 24))        /* MODER12..15 = 00 */
                | (0x55u << 24);                        /* MODER12..15 = 01: çıkış */
}

static void leds_show(uint32_t value)
{
    GPIOD_ODR = (GPIOD_ODR & ~(0xFu << 12))             /* ODR12..15 = 0 */
              | ((value & 0xFu) << 12);                 /* alt 4 bit -> PD12..PD15 */
}

int main(void)
{
    if (g_boot.magic != BOOT_MAGIC) {   /* ilk enerji: RAM'de rastgele değer var */
        g_boot.magic = BOOT_MAGIC;
        g_boot.count = 0;
    } else {                            /* reset: eski değer duruyor */
        g_boot.count++;
    }

    leds_init();
    leds_show(g_boot.count);

    for (;;) {
    }
}
