/*
 * sched.c — Basit işbirlikçi görev zamanlayıcısı (Bölüm 18).
 *
 * Zaman karşılaştırması "(int32_t)(now - next) >= 0": 32 bit sayaç taşsa bile doğru
 * (iki zaman arasındaki fark 2^31 ms = 24,8 günden küçük olduğu sürece).
 *
 * Sonraki zaman "next += period" ile ilerler, "next = now + period" ile değil: görev biraz geç
 * çalışsa bile ortalama periyot kaymaz. Görev bir periyottan fazla geciktiyse (aşırı yük)
 * kaçırılan periyotlar art arda çalıştırılmaz; atlanır ve sayılır.
 */
#include "sched.h"

void sched_init(sched_task_t *tasks, size_t count, uint32_t now_ms)
{
    for (size_t i = 0; i < count; i++) {
        tasks[i].next_ms = now_ms + tasks[i].period_ms;
        tasks[i].runs = 0u;
        tasks[i].skipped = 0u;
    }
}

size_t sched_run(sched_task_t *tasks, size_t count, uint32_t now_ms)
{
    size_t ran = 0;

    for (size_t i = 0; i < count; i++) {
        sched_task_t *t = &tasks[i];
        if ((int32_t)(now_ms - t->next_ms) < 0) {
            continue;                                   /* henüz zamanı gelmedi */
        }
        t->next_ms += t->period_ms;
        if ((int32_t)(now_ms - t->next_ms) >= 0) {      /* bir periyottan fazla geç kaldı */
            uint32_t late = now_ms - t->next_ms;
            t->skipped += late / t->period_ms + 1u;
            t->next_ms = now_ms + t->period_ms;         /* yeniden hizala */
        }
        t->fn(t->ctx);
        t->runs++;
        ran++;
    }
    return ran;
}
