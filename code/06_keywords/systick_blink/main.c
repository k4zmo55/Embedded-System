/*
 * main.c — Bölüm 6 mini projesi: SysTick kesmesi her 1 ms'de bir sayacı artırır,
 * ana döngü bu sayaca bakarak LED'leri yakıp söndürür.
 *
 *   make            iki program derler:
 *                     blink_ok.elf   g_ticks volatile        -> LED'ler yanıp söner
 *                     blink_bug.elf  g_ticks volatile değil  -> LED'ler donar
 *   make flash P=blink_ok   (veya blink_bug)
 *   make lst        iki programın wait_ms() fonksiyonunu karşılaştırır
 *
 * Kullanılan register'lar:
 *   STK_CTRL 0xE000 E010, STK_LOAD 0xE000 E014, STK_VAL 0xE000 E018  (PM0214 4.5)
 *   RCC_AHB1ENR, GPIOD_MODER, GPIOD_BSRR                              (RM0090)
 * Reset sonrası işlemci 16 MHz HSI ile çalışır: 1 ms = 16 000 saat çevrimi.
 */
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_BSRR    (*(volatile uint32_t *)0x40020C18u)

#define STK_CTRL      (*(volatile uint32_t *)0xE000E010u)
#define STK_LOAD      (*(volatile uint32_t *)0xE000E014u)
#define STK_VAL       (*(volatile uint32_t *)0xE000E018u)

#define STK_CTRL_ENABLE     (1u << 0)
#define STK_CTRL_TICKINT    (1u << 1)
#define STK_CTRL_CLKSOURCE  (1u << 2)       /* 1: işlemci saati (AHB) */

#define HSI_HZ        16000000u
#define LED_GREEN     12u
#define LED_RED       14u

#ifdef NO_VOLATILE
static uint32_t g_ticks;                    /* HATALI: derleyici değişmez sanar */
#else
static volatile uint32_t g_ticks;           /* ISR tarafından değiştiriliyor */
#endif

/* startup.c'deki weak SysTick_Handler'ın yerini alır */
void SysTick_Handler(void)
{
    g_ticks++;
}

/* noinline: listede ayrı bir fonksiyon olarak görünsün */
__attribute__((noinline)) static void wait_ms(uint32_t ms)
{
    uint32_t start = g_ticks;
    while ((g_ticks - start) < ms) {
        /* bekle */
    }
}

static void systick_init_1ms(void)
{
    STK_LOAD = HSI_HZ / 1000u - 1u;          /* 15999: 0'a kadar sayınca 16000 çevrim */
    STK_VAL  = 0u;                           /* sayacı sıfırla */
    STK_CTRL = STK_CTRL_CLKSOURCE | STK_CTRL_TICKINT | STK_CTRL_ENABLE;
}

int main(void)
{
    RCC_AHB1ENR |= (1u << 3);                /* GPIODEN */
    (void)RCC_AHB1ENR;                       /* ES0182 2.2.13 */
    GPIOD_MODER &= ~((3u << (LED_GREEN * 2)) | (3u << (LED_RED * 2)));
    GPIOD_MODER |=  ((1u << (LED_GREEN * 2)) | (1u << (LED_RED * 2)));

    GPIOD_BSRR = (1u << LED_GREEN);          /* yeşil yanık, kırmızı sönük başla */
    systick_init_1ms();

    for (;;) {
        wait_ms(500);
        GPIOD_BSRR = (1u << (LED_GREEN + 16)) | (1u << LED_RED);   /* yeşil söner, kırmızı yanar */
        wait_ms(500);
        GPIOD_BSRR = (1u << LED_GREEN) | (1u << (LED_RED + 16));   /* tersi */
    }
}
