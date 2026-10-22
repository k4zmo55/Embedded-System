/*
 * stack_usage.c — Fonksiyonların stack kullanımı (Bölüm 8.2-8.3).
 *
 * Sadece ARM için derlenir (kart gerekmez):
 *   make stack_usage.su     GCC'nin her fonksiyon için hesapladığı stack kullanımı
 *   make stack_usage.lst    stack çerçevesinin kurulduğu komutlar
 *   make stack_warn         256 byte'tan fazla stack kullanan fonksiyonlara uyarı
 */
#include <stdint.h>
#include <stddef.h>

struct node {
    int32_t      value;
    struct node *next;
};

/* Dış bir fonksiyon: derleyici içini bilmez, gerçekten çağırmak zorunda kalır */
void consume(const uint8_t *buf, size_t n);

/* 1) Yaprak fonksiyon: başka fonksiyon çağırmaz, her şey register'larda */
uint32_t leaf(uint32_t a, uint32_t b)
{
    return (a * 3u) + (b >> 1);
}

/* 2) Yerel dizi + çağrı: dizi stack'te */
void with_buffer(uint8_t seed)
{
    uint8_t buf[64];
    for (size_t i = 0; i < sizeof(buf); i++) {
        buf[i] = (uint8_t)(seed + i);
    }
    consume(buf, sizeof(buf));
}

/* 3) Büyük yerel dizi: 1 KB stack */
void big_local(void)
{
    uint8_t frame[1024];
    for (size_t i = 0; i < sizeof(frame); i++) {
        frame[i] = (uint8_t)i;
    }
    consume(frame, sizeof(frame));
}

/* 4) Özyineleme: her düğüm için bir stack çerçevesi.
 *    noinline: GCC -O2'de özyinelemeyi kendi içine birkaç kat açabiliyor (7 düğümü tek
 *    çerçevede işleyen 48 byte'lık bir fonksiyon); burada "bir çağrı = bir düğüm" kalsın. */
__attribute__((noinline))
int32_t sum_rec(const struct node *n)
{
    if (n == NULL) {
        return 0;
    }
    int32_t rest = sum_rec(n->next);
    consume((const uint8_t *)&rest, sizeof(rest));     /* kuyruk özyinelemesini engeller */
    return n->value + rest;
}

/* 5) Aynı iş döngüyle: sabit stack */
int32_t sum_iter(const struct node *n)
{
    int32_t s = 0;
    for (; n != NULL; n = n->next) {
        s += n->value;
    }
    return s;
}

/* 6) Değişken uzunluklu dizi (VLA): boyut çalışma anında, stack kullanımı bilinemez */
void vla(size_t n)
{
    uint8_t tmp[n];
    for (size_t i = 0; i < n; i++) {
        tmp[i] = 0;
    }
    consume(tmp, n);
}
