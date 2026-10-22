/*
 * counter.c — counter modülünün gerçekleştirimi (Bölüm 5.6).
 *
 *   g_event_count : dış bağlantılı (external linkage), başka dosyalar extern ile kullanır
 *   s_peak        : static: iç bağlantılı, sadece bu dosya görür
 *   update_peak() : static fonksiyon: dışarıdan çağrılamaz, adı başka dosyayla çakışmaz
 */
#include "counter.h"

uint32_t g_event_count;             /* TANIM: bellek burada ayrılır (.bss) */

static uint32_t s_peak;             /* modüle özel durum */

static void update_peak(uint32_t n)
{
    if (n > s_peak) {
        s_peak = n;
    }
}

void counter_add(uint32_t n)
{
    static uint32_t calls;          /* fonksiyon içi static: çağrılar arasında korunur */
    calls++;
    g_event_count += n;
    update_peak(n);
    (void)calls;
}

uint32_t counter_peak(void)
{
    return s_peak;
}
