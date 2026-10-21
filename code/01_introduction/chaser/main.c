/*
 * main.c — Bölüm 1 mini projesi: dört kullanıcı LED'iyle dönen ışık (LED chaser).
 *
 * LED'ler kartta bir çember üzerinde: LD4 yeşil (PD12, sol), LD3 turuncu (PD13, üst),
 * LD5 kırmızı (PD14, sağ), LD6 mavi (PD15, alt). PD12 → PD15 sırası saat yönüdür.
 *
 * Startup kodu .data/.bss hazırlamadığı için global değişken yok; LED sırası
 * const dizide (Flash'ta) duruyor.
 *
 * Derleme: make        Karta yükleme: make flash
 */
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

#define LED_MASK      (0xFu << 12)     /* ODR bit 15:12 = PD15..PD12 */
#define STEP_DELAY    300000u

static const uint32_t led_order[] = { 12u, 13u, 14u, 15u };   /* saat yönü */

static void delay(volatile uint32_t count)
{
    while (count--) {
    }
}

int main(void)
{
    RCC_AHB1ENR |= (1u << 3);              /* GPIODEN: D portunun saati */

    /* MODER15..MODER12 = bit 31:24. Hepsini temizle, sonra her birine 01 yaz. */
    GPIOD_MODER &= ~0xFF000000u;
    GPIOD_MODER |=  0x55000000u;           /* 0b01010101 << 24 */

    for (;;) {
        for (uint32_t i = 0; i < 4u; i++) {
            /* Sadece LED bitlerini değiştir: önce dördünü söndür, sıradakini yak */
            GPIOD_ODR = (GPIOD_ODR & ~LED_MASK) | (1u << led_order[i]);
            delay(STEP_DELAY);
        }
    }
}
