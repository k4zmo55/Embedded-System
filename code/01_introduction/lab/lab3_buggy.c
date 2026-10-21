/*
 * lab3_buggy.c — Lab 1.3: Bu program turuncu LED'i (LD3, PD13) yakıp söndürmek için
 * yazıldı ama kartta hiçbir LED yanmıyor. Üç hata var; bul ve düzelt.
 * Düzeltilmiş hali: lab3_fixed.c
 *
 * Derleme: make lab3_buggy.elf   (derlenir ama çalışmaz)
 */
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

#define LED_ORANGE    13u

static void delay(volatile uint32_t count)
{
    while (count--) {
    }
}

int main(void)
{
    GPIOD_MODER = (1u << LED_ORANGE);

    for (;;) {
        GPIOD_ODR ^= (1u << LED_ORANGE);
        delay(500000);
    }
}
