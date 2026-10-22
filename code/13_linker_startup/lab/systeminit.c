/*
 * systeminit.c — Lab 13.3 çözümü: startup'taki weak SystemInit'i ezmek.
 *
 * startup.c'deki SystemInit weak tanımlıdır. Aynı adla güçlü (normal) bir tanım yazınca
 * linker onu seçer. Buradaki sürüm FPU'yu açar ve main'e gelmeden mavi LED'i (PD15) yakar:
 * LED yanıyorsa bizim SystemInit çalışmış demektir. main de float hesaplayıp FPU'yu kullanır.
 *
 *   make systeminit.elf
 */
#include <stdint.h>

#define SCB_CPACR     (*(volatile uint32_t *)0xE000ED88u)
#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

volatile float g_ratio = 3.0f;

void SystemInit(void)
{
    SCB_CPACR |= (0xFu << 20);                          /* CP10, CP11 = 11: FPU tam erişim */
    __asm__ volatile("dsb\n\tisb");

    RCC_AHB1ENR |= (1u << 3);                           /* GPIODEN = 1 */
    GPIOD_MODER = (GPIOD_MODER & ~(3u << 30)) | (1u << 30);  /* MODER15 = 01: çıkış */
    GPIOD_ODR |= (1u << 15);                            /* mavi LED: "SystemInit çalıştı" */
}

int main(void)
{
    g_ratio = g_ratio * 1.5f;                           /* FPU kapalı olsaydı UsageFault */
    for (;;) {
    }
}
