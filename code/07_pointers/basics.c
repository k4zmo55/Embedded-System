/*
 * basics.c — Adres, işaretçi, * ve & (Bölüm 6.1-6.2).
 *
 * Adreslerin kendisi her çalıştırmada ve her platformda farklıdır; bu yüzden
 * program adresleri değil, adres FARKLARINI (byte cinsinden) yazdırır.
 *
 * Derleme: make basics    Çalıştırma: ./basics
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

/* İki adres arasındaki fark, byte cinsinden */
#define BYTES(a, b) ((long)((const char *)(a) - (const char *)(b)))

struct sample {
    uint32_t time;
    int16_t  value;
    uint8_t  channel;
};

static void set_to_42(int *p)
{
    *p = 42;                         /* p'nin gösterdiği yere yaz */
}

int main(void)
{
    int x = 10;
    int *p = &x;                     /* p, x'in adresini tutar */

    printf("== 1) * ve & ==\n");
    printf("x = %d, *p = %d\n", x, *p);
    *p = 20;                         /* x'i p üzerinden değiştir */
    printf("*p = 20 sonrası x = %d\n", x);
    set_to_42(&x);                   /* fonksiyon, adres sayesinde x'i değiştirir */
    printf("set_to_42(&x) sonrası x = %d\n", x);

    printf("\n== 2) p + 1 kaç byte ilerler? ==\n");
    char          c[2];
    uint16_t      h[2];
    uint32_t      w[2];
    double        d[2];
    struct sample s[2];
    printf("char          : %ld\n", BYTES(&c[0] + 1, &c[0]));
    printf("uint16_t      : %ld\n", BYTES(&h[0] + 1, &h[0]));
    printf("uint32_t      : %ld\n", BYTES(&w[0] + 1, &w[0]));
    printf("double        : %ld\n", BYTES(&d[0] + 1, &d[0]));
    printf("struct sample : %ld\n", BYTES(&s[0] + 1, &s[0]));

    printf("\n== 3) Dizi ve işaretçi ==\n");
    int a[5] = { 10, 20, 30, 40, 50 };
    int *q = a;                      /* a, &a[0]'a dönüşür */
    printf("a[2] = %d, *(a + 2) = %d, *(q + 2) = %d, q[2] = %d, 2[a] = %d\n",
           a[2], *(a + 2), *(q + 2), q[2], 2[a]);
    printf("sizeof(a) = %zu, sizeof(q) = %zu\n", sizeof(a), sizeof(q));
    printf("eleman sayısı = sizeof(a) / sizeof(a[0]) = %zu\n", sizeof(a) / sizeof(a[0]));
    int *end = a + 5;                /* dizinin bir ötesi: karşılaştırma için geçerli */
    ptrdiff_t n = end - q;           /* işaretçi farkı: eleman sayısı */
    printf("end - q = %td eleman = %ld byte\n", n, BYTES(end, q));

    printf("\n== 4) *p++ ve (*p)++ ==\n");
    q = a;
    int v = *q++;                    /* önce *q okunur, sonra q ilerler */
    printf("v = *q++   -> v = %d, q artık a[%td]'yi gösteriyor\n", v, q - a);
    (*q)++;                          /* gösterilen değer artar, q yerinde */
    printf("(*q)++     -> a[1] = %d, q hâlâ a[%td]'de\n", a[1], q - a);
    v = *++q;                        /* önce q ilerler, sonra okunur */
    printf("v = *++q   -> v = %d, q artık a[%td]'yi gösteriyor\n", v, q - a);
    return 0;
}
