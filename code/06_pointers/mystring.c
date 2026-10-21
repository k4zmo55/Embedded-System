/*
 * mystring.c — Kendi strlen, strcpy, memcpy, memset ve memmove uygulamalarımız
 * (Bölüm 6.3, Lab 6.3). Mülakatların en sık canlı kodlama soruları.
 *
 * Bütün fonksiyonlar my_ önekiyle yazıldı ki C kütüphanesindekilerle karışmasın.
 * main() her fonksiyonu kütüphanedekiyle karşılaştırarak test eder.
 *
 * Derleme: make mystring    Çalıştırma: ./mystring  (bütün testler geçerse "OK")
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>

/* Uzunluk: '\0'a kadar say ('\0' sayılmaz) */
size_t my_strlen(const char *s)
{
    const char *p = s;
    while (*p != '\0') {
        p++;
    }
    return (size_t)(p - s);           /* işaretçi farkı = karakter sayısı */
}

/* Kopyala: '\0' dahil. Hedefte yeterli yer olduğunu ÇAĞIRAN garanti eder. */
char *my_strcpy(char *dst, const char *src)
{
    char *ret = dst;
    while ((*dst++ = *src++) != '\0') {
        /* atama, karşılaştırma ve ilerleme tek satırda */
    }
    return ret;
}

/* Sınırlı kopyalama: en çok size-1 karakter, sonuç HER ZAMAN '\0' ile biter.
 * Dönüş: kaynağın uzunluğu (>= size ise metin kesildi demektir). */
size_t my_strlcpy(char *dst, const char *src, size_t size)
{
    size_t len = my_strlen(src);
    if (size > 0) {
        size_t n = (len < size - 1) ? len : size - 1;
        for (size_t i = 0; i < n; i++) {
            dst[i] = src[i];
        }
        dst[n] = '\0';
    }
    return len;
}

/* Byte byte kopyala. Bölgeler çakışırsa davranış tanımsızdır (C11 7.24.2.1). */
void *my_memcpy(void *dst, const void *src, size_t n)
{
    uint8_t *d = dst;                 /* void * byte'lara erişmek için çevrilir */
    const uint8_t *s = src;
    while (n--) {
        *d++ = *s++;
    }
    return dst;
}

/* Her byte'ı (uint8_t)c yap */
void *my_memset(void *dst, int c, size_t n)
{
    uint8_t *d = dst;
    while (n--) {
        *d++ = (uint8_t)c;
    }
    return dst;
}

/* Çakışan bölgelerde de doğru: hedef kaynaktan sonraysa sondan başa kopyala */
void *my_memmove(void *dst, const void *src, size_t n)
{
    uint8_t *d = dst;
    const uint8_t *s = src;
    if (d == s || n == 0) {
        return dst;
    }
    if (d < s) {                      /* hedef önde: baştan sona güvenli */
        while (n--) {
            *d++ = *s++;
        }
    } else {                          /* hedef arkada: sondan başa */
        d += n;
        s += n;
        while (n--) {
            *--d = *--s;
        }
    }
    return dst;
}

int main(void)
{
    char buf[16];

    assert(my_strlen("") == 0);
    assert(my_strlen("STM32F407") == 9);

    assert(my_strcpy(buf, "LED") == buf && strcmp(buf, "LED") == 0);

    assert(my_strlcpy(buf, "PD12", sizeof(buf)) == 4 && strcmp(buf, "PD12") == 0);
    assert(my_strlcpy(buf, "cok uzun bir metin", 8) == 18 && strcmp(buf, "cok uzu") == 0);

    uint32_t src[4] = { 1, 2, 3, 4 }, dst[4] = { 0 };
    my_memcpy(dst, src, sizeof(src));
    assert(memcmp(dst, src, sizeof(src)) == 0);

    my_memset(buf, 0xAA, sizeof(buf));
    for (size_t i = 0; i < sizeof(buf); i++) {
        assert((uint8_t)buf[i] == 0xAA);
    }

    /* Çakışan bölgeler: "123456789" -> 2 sağa kaydır */
    char a[16] = "123456789", b[16] = "123456789";
    my_memmove(a + 2, a, 7);
    memmove(b + 2, b, 7);
    printf("my_memmove(a + 2, a, 7) -> \"%s\"\n", a);
    assert(strcmp(a, b) == 0 && strcmp(a, "121234567") == 0);

    /* Aynı kaydırmayı my_memcpy ile yapmak: tanımsız davranış, sonuç bozuk */
    char c[16] = "123456789";
    my_memcpy(c + 2, c, 7);
    printf("my_memcpy (a + 2, a, 7) -> \"%s\"   (çakışma: bozuk)\n", c);

    /* Sola kaydırma (hedef önde) */
    char e[16] = "123456789";
    my_memmove(e, e + 2, 7);
    printf("my_memmove(a, a + 2, 7) -> \"%s\"\n", e);
    assert(strcmp(e, "345678989") == 0);

    printf("OK\n");
    return 0;
}
