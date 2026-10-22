/*
 * sched_test.c — Lab 18.3 çözümü: görev zamanlayıcısını host'ta, sahte zamanla test eder.
 *
 * sched.c zamanı parametre olarak aldığı için gerçek saate gerek yok: 0..999 ms arasında her
 * milisaniye sched_run çağrılır.
 *   Deney 1: periyotlar 100, 250, 1000 ms -> 10, 4, 1 çalışma
 *   Deney 2: "slow" görevi her çalıştığında 300 ms "bekler" (zamanı ileri atar):
 *            diğer görevler periyot kaçırır; zamanlayıcı bunu skipped'de sayar
 *   Deney 3: sayaç taşmadan hemen önce başlanır: sonuç Deney 1 ile aynı olmalı
 *
 *   make sched_test
 *   ./sched_test
 */
#include <stdio.h>
#include "sched.h"

static uint32_t s_now;                  /* sahte zaman */

static void quick(void *ctx) { (void)ctx; }
static void slow(void *ctx)  { (void)ctx; s_now += 300u; }   /* bloklayan görev */

static void report(const char *title, sched_task_t *t, size_t n)
{
    printf("%s\n", title);
    for (size_t i = 0; i < n; i++) {
        printf("  %-6s %5lu ms  runs %3lu  skipped %3lu\n", t[i].name,
               (unsigned long)t[i].period_ms, (unsigned long)t[i].runs,
               (unsigned long)t[i].skipped);
    }
}

static void simulate(sched_task_t *t, size_t n, uint32_t start, uint32_t duration)
{
    s_now = start;
    sched_init(t, n, s_now);
    while ((uint32_t)(s_now - start) <= duration) {   /* 0..duration dahil */
        sched_run(t, n, s_now);
        s_now++;                        /* 1 ms ilerle */
    }
}

int main(void)
{
    sched_task_t a[] = {
        { .name = "fast",   .fn = quick, .period_ms = 100u },
        { .name = "medium", .fn = quick, .period_ms = 250u },
        { .name = "slow",   .fn = quick, .period_ms = 1000u },
    };
    simulate(a, 3, 0u, 1000u);
    report("Deney 1: 1000 ms", a, 3);
    int ok = a[0].runs == 10u && a[1].runs == 4u && a[2].runs == 1u;

    sched_task_t b[] = {
        { .name = "fast",   .fn = quick, .period_ms = 100u },
        { .name = "slow",   .fn = slow,  .period_ms = 500u },
    };
    simulate(b, 2, 0u, 2000u);
    report("Deney 2: 300 ms bekleyen görev, 2000 ms", b, 2);
    ok = ok && b[0].skipped > 0u;

    sched_task_t c[] = {
        { .name = "fast",   .fn = quick, .period_ms = 100u },
        { .name = "medium", .fn = quick, .period_ms = 250u },
        { .name = "slow",   .fn = quick, .period_ms = 1000u },
    };
    simulate(c, 3, 0xFFFFFE00u, 1000u);   /* 512 ms sonra sayaç taşar */
    report("Deney 3: taşmanın üzerinden 1000 ms", c, 3);
    ok = ok && c[0].runs == 10u && c[1].runs == 4u && c[2].runs == 1u;

    printf("%s\n", ok ? "Hepsi geçti." : "BAŞARISIZ");
    return !ok;
}
