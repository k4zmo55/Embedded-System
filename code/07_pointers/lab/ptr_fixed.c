/*
 * ptr_fixed.c — Lab 6.5 çözümü: ptr_bugs.c'deki beş hata düzeltildi.
 *
 * Derleme: make ptr_fixed    Çalıştırma: ./ptr_fixed  (testler geçerse "OK")
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>

/* (1) Yerel diziyi döndürme: tamponu çağıran versin */
char *to_upper_copy(char *out, size_t size, const char *s)
{
    size_t i;
    if (size == 0) {
        return out;
    }
    for (i = 0; s[i] != '\0' && i < size - 1; i++) {
        out[i] = (s[i] >= 'a' && s[i] <= 'z') ? (char)(s[i] - 32) : s[i];
    }
    out[i] = '\0';
    return out;
}

/* (2) Değerleri değil adresleri al */
void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

/* (3) Parametredeki dizi bir işaretçidir: uzunluğu ayrıca al */
uint32_t checksum(const uint8_t *buf, size_t len)
{
    uint32_t sum = 0;
    for (size_t i = 0; i < len; i++) {
        sum += buf[i];
    }
    return sum;
}

/* (4) Metin sabiti değiştirilemez (Flash'tadır): değiştirilebilir bir dizi kullan */
void make_msg(char *dst)
{
    char msg[] = "LED ON";         /* RAM'de, değiştirilebilir kopya */
    msg[0] = 'l';
    strcpy(dst, msg);
}

/* (5) i < n: dizinin dışına bir eleman taşmıyor */
int average(const int *p, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += *p++;
    }
    return sum / n;
}

int main(void)
{
    char buf[32];
    assert(strcmp(to_upper_copy(buf, sizeof(buf), "pd12 on"), "PD12 ON") == 0);

    int x = 1, y = 2;
    swap(&x, &y);
    assert(x == 2 && y == 1);

    uint8_t data[4] = { 1, 2, 3, 250 };
    assert(checksum(data, sizeof(data)) == 256);

    make_msg(buf);
    assert(strcmp(buf, "lED ON") == 0);

    int v[3] = { 10, 20, 30 };
    assert(average(v, 3) == 20);

    printf("OK\n");
    return 0;
}
