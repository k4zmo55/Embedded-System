/*
 * main.c — counter modülünü kullanır (Bölüm 5.6).
 * s_peak'e ve update_peak()'e buradan erişilemez; denemek için TRY_PRIVATE tanımla:
 *   make try_private  -> "undefined reference" hatası
 */
#include "counter.h"

#ifdef TRY_PRIVATE
extern uint32_t s_peak;             /* counter.c'deki static'e ulaşmaya çalış */
#endif

int main(void)
{
    counter_add(3);
    counter_add(9);
    counter_add(4);

    uint32_t total = g_event_count;  /* extern ile paylaşılan değişken */
    uint32_t peak = counter_peak();  /* static değişkene sadece fonksiyon üzerinden */
#ifdef TRY_PRIVATE
    peak = s_peak;
#endif
    for (;;) {
        (void)total;
        (void)peak;
    }
}
