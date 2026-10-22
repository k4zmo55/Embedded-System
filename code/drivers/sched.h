/*
 * sched.h — Basit işbirlikçi (cooperative) görev zamanlayıcısı (Bölüm 18).
 *
 * Her görev bir fonksiyon ve bir periyottur. Ana döngü sched_run()'ı çağırır; zamanı gelen
 * görevler sırayla, sonuna kadar çalışır (biri diğerini kesmez). Görevler kısa olmalı ve
 * beklememelidir: bekleyen bir görev bütün diğerlerini bekletir.
 *
 *   static sched_task_t tasks[] = {
 *       { .name = "led",    .fn = led_task,    .period_ms = 250 },
 *       { .name = "button", .fn = button_task, .period_ms = 10 },
 *   };
 *   sched_init(tasks, 2, systick_ms());
 *   for (;;) { sched_run(tasks, 2, systick_ms()); __WFI(); }
 *
 * Donanımdan bağımsızdır: zaman parametre olarak verilir; host'ta test edilebilir.
 */
#ifndef SCHED_H
#define SCHED_H

#include <stddef.h>
#include <stdint.h>

typedef void (*sched_fn_t)(void *ctx);

typedef struct {
    const char *name;
    sched_fn_t  fn;
    void       *ctx;                /* fn'e aynen verilir */
    uint32_t    period_ms;
    uint32_t    next_ms;            /* bir sonraki çalışma zamanı */
    uint32_t    runs;               /* kaç kez çalıştı */
    uint32_t    skipped;            /* kaçırılan periyot sayısı (aşırı yük) */
} sched_task_t;

void sched_init(sched_task_t *tasks, size_t count, uint32_t now_ms);
size_t sched_run(sched_task_t *tasks, size_t count, uint32_t now_ms);

#endif /* SCHED_H */
