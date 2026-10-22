/*
 * ptr_bugs.c — Lab 6.5: Her fonksiyonda bir işaretçi hatası var. Bul ve düzelt.
 * Düzeltilmiş hali: ptr_fixed.c
 *
 * Bu dosya sadece derlenir (çalıştırılmaz): make ptr_bugs  (-Wall -Wextra uyarılarına bak)
 */
#include <stdint.h>
#include <stddef.h>
#include <string.h>

/* (1) Metnin büyük harfli kopyasını döndür */
char *to_upper_copy(const char *s)
{
    char out[32];
    size_t i;
    for (i = 0; s[i] != '\0' && i < sizeof(out) - 1; i++) {
        out[i] = (s[i] >= 'a' && s[i] <= 'z') ? (char)(s[i] - 32) : s[i];
    }
    out[i] = '\0';
    return out;
}

/* (2) İki değeri takas et */
void swap(int a, int b)
{
    int t = a;
    a = b;
    b = t;
}

/* (3) Tampondaki byte'ların toplamı */
uint32_t checksum(const uint8_t buf[64])
{
    uint32_t sum = 0;
    for (size_t i = 0; i < sizeof(buf); i++) {
        sum += buf[i];
    }
    return sum;
}

/* (4) Mesajı bir tampona kopyala */
void make_msg(char *dst)
{
    char *msg = "LED ON";
    msg[0] = 'l';                  /* küçük harfe çevir */
    strcpy(dst, msg);
}

/* (5) Sayıların ortalaması (n > 0 garanti) */
int average(const int *p, int n)
{
    int sum = 0;
    for (int i = 0; i <= n; i++) {
        sum += *p++;
    }
    return sum / n;
}
