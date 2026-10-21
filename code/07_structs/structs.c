/*
 * structs.c — Yapı temelleri ve memcmp tuzağı (Bölüm 7.1-7.2).
 *
 * Derleme: make structs    Çalıştırma: ./structs
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    uint8_t  channel;            /* 1 byte + 3 byte dolgu */
    uint32_t timestamp;
    int16_t  value;              /* 2 byte + 2 byte sondaki dolgu */
} sample_t;

/* Yapıyı değerle almak bütün yapıyı kopyalar; işaretçiyle almak sadece adresi */
static void print_sample(const sample_t *s)
{
    printf("  ch=%u t=%u v=%d\n", (unsigned)s->channel, (unsigned)s->timestamp, s->value);
}

/* Doğru karşılaştırma: alan alan */
static bool sample_equal(const sample_t *a, const sample_t *b)
{
    return a->channel == b->channel && a->timestamp == b->timestamp && a->value == b->value;
}

static void dump(const char *name, const void *p, size_t n)
{
    const uint8_t *b = p;
    printf("  %s:", name);
    for (size_t i = 0; i < n; i++) {
        printf(" %02X", b[i]);
    }
    printf("\n");
}

int main(void)
{
    printf("== 1) ilk değer, kopyalama, -> ==\n");
    sample_t a = { .channel = 2, .timestamp = 1000, .value = -5 };   /* designated initializer */
    sample_t b = a;                                                  /* bütün yapı kopyalanır */
    b.value = 7;
    sample_t *p = &b;
    p->channel = 3;                                                  /* (*p).channel ile aynı */
    print_sample(&a);
    print_sample(&b);

    printf("\n== 2) sizeof ve offsetof ==\n");
    printf("  sizeof(sample_t) = %zu (alanların toplamı 7)\n", sizeof(sample_t));
    printf("  offsetof: channel=%zu timestamp=%zu value=%zu\n",
           offsetof(sample_t, channel), offsetof(sample_t, timestamp), offsetof(sample_t, value));

    printf("\n== 3) memcmp tuzağı: dolgu byte'ları ==\n");
    sample_t x, y;
    memset(&x, 0x00, sizeof(x));             /* dolgular 00 */
    memset(&y, 0xEE, sizeof(y));             /* dolgular EE (çöp gibi) */
    x.channel = y.channel = 1;
    x.timestamp = y.timestamp = 0x11223344;
    x.value = y.value = 0x5566;
    dump("x", &x, sizeof(x));
    dump("y", &y, sizeof(y));
    printf("  memcmp(&x, &y)    -> %s\n", memcmp(&x, &y, sizeof(x)) == 0 ? "eşit" : "FARKLI");
    printf("  sample_equal(x, y) -> %s\n", sample_equal(&x, &y) ? "eşit" : "FARKLI");
    return 0;
}
