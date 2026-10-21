/*
 * fnptr.c — Fonksiyon işaretçileri: callback, qsort, atlama tablosu ve
 * tablo tabanlı durum makinesi (Bölüm 6.6, 6.8).
 *
 * Derleme: make fnptr    Çalıştırma: ./fnptr
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

/* ---------- 1) Söz dizimi ve typedef ---------- */
static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }

typedef int (*binop_t)(int, int);              /* "iki int alıp int döndüren fonksiyona işaretçi" */

/* ---------- 2) Callback: olay olunca kayıtlı fonksiyonu çağır ---------- */
typedef void (*button_cb_t)(uint32_t press_count);

static button_cb_t s_on_press;                 /* NULL: kayıtlı fonksiyon yok */

static void button_register(button_cb_t cb) { s_on_press = cb; }

static void button_simulate_press(void)        /* gerçekte EXTI ISR'ı çağırır (Bölüm 18) */
{
    static uint32_t count;
    count++;
    if (s_on_press != NULL) {                  /* çağırmadan önce NULL kontrolü */
        s_on_press(count);
    }
}

static void print_press(uint32_t n) { printf("  callback: butona %u. kez basıldı\n", (unsigned)n); }

/* ---------- 3) void * ile genel fonksiyon: qsort ---------- */
static int cmp_u16(const void *a, const void *b)
{
    uint16_t x = *(const uint16_t *)a;         /* void * önce gerçek tipe çevrilir */
    uint16_t y = *(const uint16_t *)b;
    return (x > y) - (x < y);                  /* -1, 0, 1 (taşma yok, x - y'den güvenli) */
}

/* ---------- 4) Atlama tablosu (jump table) ---------- */
enum op { OP_ADD, OP_SUB, OP_COUNT };
static const binop_t op_table[OP_COUNT] = { [OP_ADD] = add, [OP_SUB] = sub };

static int run_op(unsigned op, int a, int b)
{
    if (op >= OP_COUNT) {                      /* sınır kontrolü: yoksa rastgele adrese atlar */
        return 0;
    }
    return op_table[op](a, b);
}

/* ---------- 5) Tablo tabanlı durum makinesi: trafik lambası ---------- */
enum state { RED, RED_YELLOW, GREEN, YELLOW, STATE_COUNT };

struct state_desc {
    const char *name;
    uint32_t    duration_s;
    enum state  next;
    void      (*on_enter)(void);               /* duruma girerken çağrılır (NULL olabilir) */
};

static void beep(void) { printf("  (yayalar için bip)\n"); }

static const struct state_desc fsm[STATE_COUNT] = {
    [RED]        = { "KIRMIZI",      5, RED_YELLOW, beep },
    [RED_YELLOW] = { "KIRMIZI+SARI", 1, GREEN,      NULL },
    [GREEN]      = { "YEŞİL",        4, YELLOW,     NULL },
    [YELLOW]     = { "SARI",         1, RED,        NULL },
};

int main(void)
{
    printf("== 1) fonksiyon işaretçisi ==\n");
    int (*fp)(int, int) = add;                 /* typedef'siz yazım */
    binop_t op = sub;                          /* typedef'li yazım */
    printf("fp(7, 2) = %d, (*fp)(7, 2) = %d, op(7, 2) = %d\n", fp(7, 2), (*fp)(7, 2), op(7, 2));

    printf("\n== 2) callback ==\n");
    button_simulate_press();                   /* kayıtlı fonksiyon yok: hiçbir şey olmaz */
    button_register(print_press);
    button_simulate_press();
    button_simulate_press();

    printf("\n== 3) qsort + karşılaştırma fonksiyonu ==\n");
    uint16_t adc[] = { 3012, 87, 4095, 1500, 0, 2048 };
    size_t n = sizeof(adc) / sizeof(adc[0]);
    qsort(adc, n, sizeof(adc[0]), cmp_u16);
    for (size_t i = 0; i < n; i++) {
        printf("%u ", (unsigned)adc[i]);
    }
    printf("\n");

    printf("\n== 4) atlama tablosu ==\n");
    printf("run_op(OP_ADD, 7, 2) = %d, run_op(OP_SUB, 7, 2) = %d, run_op(9, 7, 2) = %d\n",
           run_op(OP_ADD, 7, 2), run_op(OP_SUB, 7, 2), run_op(9, 7, 2));

    printf("\n== 5) durum makinesi ==\n");
    enum state s = RED;
    for (int step = 0; step < 5; step++) {
        const struct state_desc *d = &fsm[s];
        printf("%u s  %s\n", (unsigned)d->duration_s, d->name);
        if (d->on_enter != NULL) {
            d->on_enter();
        }
        s = d->next;
    }
    return 0;
}
