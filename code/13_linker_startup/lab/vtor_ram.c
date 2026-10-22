/*
 * vtor_ram.c — Lab 13.2 çözümü: vektör tablosunu RAM'e taşımak.
 *
 * Flash'taki tablo RAM'deki bir diziye kopyalanır, VTOR o diziyi gösterecek şekilde
 * ayarlanır. Artık bir kesmenin işleyicisi çalışma anında değiştirilebilir.
 * Burada SysTick kesmesinin işleyicisi çalışma anında atanıyor; yeşil LED yanıp söner.
 *
 *   make vtor_ram.elf
 */
#include <stdint.h>

#define SCB_VTOR      (*(volatile uint32_t *)0xE000ED08u)
#define STK_CTRL      (*(volatile uint32_t *)0xE000E010u)
#define STK_LOAD      (*(volatile uint32_t *)0xE000E014u)
#define STK_VAL       (*(volatile uint32_t *)0xE000E018u)
#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

#define VECTOR_COUNT  (16u + 82u)       /* 98 giriş = 392 byte */
#define SYSTICK_IRQ   15u

typedef void (*vector_t)(void);
extern const vector_t vector_table[VECTOR_COUNT];      /* startup.c, Flash'ta */

/* VTOR: tablo, giriş sayısını kapsayan 2'nin kuvvetine hizalı olmalı (en az 128 kelime).
 * 98 giriş -> 128 giriş -> 512 byte hizalama. */
__attribute__((aligned(512))) static vector_t s_ram_vectors[VECTOR_COUNT];

static void blink_handler(void)
{
    GPIOD_ODR ^= (1u << 12);            /* ODR12'yi tersle */
}

int main(void)
{
    for (uint32_t i = 0; i < VECTOR_COUNT; i++) {
        s_ram_vectors[i] = vector_table[i];             /* tabloyu RAM'e kopyala */
    }
    s_ram_vectors[SYSTICK_IRQ] = blink_handler;         /* SysTick işleyicisini değiştir */

    __asm__ volatile("cpsid i" ::: "memory");           /* taşıma sırasında kesme gelmesin */
    SCB_VTOR = (uint32_t)s_ram_vectors;                 /* TBLOFF: tablonun yeni adresi */
    __asm__ volatile("dsb\n\tisb\n\tcpsie i" ::: "memory");

    RCC_AHB1ENR |= (1u << 3);                           /* GPIODEN = 1 */
    GPIOD_MODER = (GPIOD_MODER & ~(3u << 24)) | (1u << 24);

    STK_LOAD = 16000000u / 4u - 1u;                     /* HSI 16 MHz: 0,25 s */
    STK_VAL  = 0u;
    STK_CTRL = 7u;                                      /* CLKSOURCE | TICKINT | ENABLE */

    for (;;) {
    }
}
