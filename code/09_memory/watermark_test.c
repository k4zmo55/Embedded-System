/*
 * watermark_test.c — stack_watermark fonksiyonlarının bilgisayarda testi (Bölüm 8.3).
 *
 * Gerçek stack yerine bir dizi kullanılır: "stack" dizinin sonundan aşağı doğru
 * kullanılmış gibi yazılır, sonra ölçüm beklenen değerle karşılaştırılır.
 *
 * Derleme: make watermark_test    Çalıştırma: ./watermark_test
 */
#include <stdio.h>
#include <assert.h>
#include "stack_watermark.h"

#define WORDS 256                       /* 1 KB'lık sahte stack */

static uint32_t fake_stack[WORDS];

/* Stack'in tepesinden aşağı doğru 'bytes' kadar alanı kullanılmış gibi yaz */
static void simulate_use(size_t bytes)
{
    uint32_t *top = &fake_stack[WORDS];
    for (size_t i = 1; i <= bytes / 4; i++) {
        top[-(ptrdiff_t)i] = (uint32_t)i;          /* desenden farklı herhangi bir değer */
    }
}

int main(void)
{
    uint32_t *bottom = fake_stack, *top = &fake_stack[WORDS];

    stack_paint(bottom, top);
    printf("boyandıktan sonra       : %4zu byte kullanılmış\n", stack_high_water(bottom, top));
    assert(stack_high_water(bottom, top) == 0);

    simulate_use(200);
    printf("200 byte kullanınca     : %4zu byte\n", stack_high_water(bottom, top));
    assert(stack_high_water(bottom, top) == 200);

    simulate_use(64);                               /* daha az kullanım: su seviyesi düşmez */
    printf("sonra 64 byte kullanınca: %4zu byte (en yüksek seviye kalır)\n",
           stack_high_water(bottom, top));
    assert(stack_high_water(bottom, top) == 200);

    simulate_use(1024);                             /* bütün bölge */
    printf("bütün bölge kullanılınca: %4zu byte -> taşma olmuş olabilir!\n",
           stack_high_water(bottom, top));
    assert(stack_high_water(bottom, top) == 1024);

    printf("OK\n");
    return 0;
}
