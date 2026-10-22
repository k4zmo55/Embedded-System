/*
 * dowhile.c — Çok satırlı makrolarda do { } while (0) (Bölüm 9.3).
 *
 *   make dowhile_bad    süslü parantezli makro if/else içinde derleme hatası verir
 *   make dowhile        do-while(0) ile doğru sürüm derlenir ve çalışır
 */
#include <stdio.h>
#include <stdint.h>

static uint32_t s_odr;              /* GPIOD->ODR yerine */

#ifdef SHOW_BAD
/* HATALI: { } bloğu; çağrıdaki ';' fazladan boş bir deyim olur */
#define LED_TOGGLE(pin)  { s_odr ^= (1u << (pin)); printf("PD%u -> %u\n", (pin), \
                           (unsigned)((s_odr >> (pin)) & 1u)); }
#else
/* DOĞRU: tek bir deyim gibi davranır, ';' ile biter */
#define LED_TOGGLE(pin)                                               \
    do {                                                              \
        s_odr ^= (1u << (pin));                                       \
        printf("PD%u -> %u\n", (pin), (unsigned)((s_odr >> (pin)) & 1u)); \
    } while (0)
#endif

int main(void)
{
    int error = 0;
    for (int k = 0; k < 2; k++) {
        if (error)
            LED_TOGGLE(14u);        /* kırmızı */
        else
            LED_TOGGLE(12u);        /* yeşil */
        error = !error;
    }
    return 0;
}
